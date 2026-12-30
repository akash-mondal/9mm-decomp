#include "game/CCollisionComponent.h"
#include "game/CCollisionManager.h"
#include "game/CComponentCollision.h"
#include "game/CGameObject.h"
#include "game/CHealthComponent.h"
#include "game/CLevel.h"
#include "game/CTriLooseOctTree.h"
#include "game/CZone.h"
#include "game/SCollisionTriangleInfo.h"
#include "glitch/IDevice.h"
#include "glitch/core/aabbox3d.h"
#include "glitch/core/triangle3d.h"
#include "glitch/core/vector4d.h"
#include "glitch/scene/ISceneNode.h"
#include "glitch/video/CMaterial.h"
#include "glitch/video/CMaterialRenderer.h"
#include "glitch/video/CMaterialRendererManager.h"
#include "glitch/video/CNullDriver.h"
#include "glitch/video/IVideoDriver.h"
#include "glitch/video/SColor.h"
#include "glitch/video/detail/IMaterialParameters.h"

extern glitch::IDevice **g_00514658;
extern char vt_005211a8[];

static_assert(__builtin_offsetof(CGameObject, m_healthComponent) == 0x100, "CGameObject::m_healthComponent offset");
static_assert(__builtin_offsetof(IComponent, m_gameObject) == 0x4, "IComponent::m_gameObject offset");
static_assert(__builtin_offsetof(IComponent, m_unk_C) == 0xC, "IComponent::m_unk_C offset");
static_assert(__builtin_offsetof(CHealthComponent, m_unk_A0) == 0xA0, "CHealthComponent::m_unk_A0 offset");
static_assert(__builtin_offsetof(CCollisionComponent, m_unk_50) == 0x50, "CCollisionComponent::m_unk_50 offset");
static_assert(__builtin_offsetof(CCollisionComponent, m_componentCollision) == 0x28,
              "CCollisionComponent::m_componentCollision offset");
static_assert(__builtin_offsetof(CGameObject, m_unk_7C) == 0x7C, "CGameObject::m_unk_7C offset");
static_assert(__builtin_offsetof(CGameObject, m_unk_CC) == 0xCC, "CGameObject::m_unk_CC offset");
static_assert(__builtin_offsetof(CLevel, m_collisionManager) == 0x9C, "CLevel::m_collisionManager offset");
static_assert(__builtin_offsetof(CZone, m_unk_C8) == 0xC8, "CZone::m_unk_C8 offset");

typedef glitch::video::detail::IMaterialParameters<glitch::video::CMaterial,
    glitch::ISharedMemoryBlockHeader<glitch::video::CMaterial> > CMaterialParameters;

static bool IsSelectableCollision(const SCollisionTriangleInfo &info)
{
    const unsigned char state = static_cast<unsigned char>(info.m_unk_C);
    return state != 0 && state != 0xff;
}

CCollisionComponent::CCollisionComponent(CGameObject *gameObject)
    : IComponent(gameObject), m_unk_5C(glitch::core::matrix4::E_CONSTRUCTOR_0)
{
    *reinterpret_cast<void **>(this) = vt_005211a8;
    m_gameObject = gameObject;
    m_unk_8 = 0;
    m_unk_C = false;
    m_unk_D = true;

    m_unk_10.MinEdge = glitch::core::vector3df(-1.0f, -1.0f, -1.0f);
    m_unk_10.MaxEdge = glitch::core::vector3df(1.0f, 1.0f, 1.0f);

    for (int i = 0; i < 16; ++i)
        m_unk_5C.M[i] = 0.0f;
    m_unk_5C.M[0] = 1.0f;
    m_unk_5C.M[5] = 1.0f;
    m_unk_5C.M[10] = 1.0f;
    m_unk_5C.M[15] = 1.0f;
    m_unk_5C.definitelyIdentityMatrix = true;

    m_triLooseOctTree = 0;
    m_unk_A0 = -1;
    m_unk_50 = false;
}

CCollisionComponent::~CCollisionComponent()
{
    *reinterpret_cast<void **>(this) = vt_005211a8;
    if (m_unk_A0 >= 0)
        CLevel::GetLevel()->m_collisionManager->RemoveCollisionObject(m_unk_A0, this);

    if (m_triLooseOctTree) {
        delete m_triLooseOctTree;
        m_triLooseOctTree = 0;
    }

    if (m_componentCollision && m_componentCollision != m_unk_8)
        delete m_componentCollision;
}

bool CCollisionComponent::IsCollisionEnabled() const
{
    if (!m_unk_50)
        return false;
    if (!m_gameObject)
        return true;
    if (!m_gameObject->IsVisible())
        return false;
    return m_gameObject->m_unk_13C;
}

int CCollisionComponent::GetType() const
{
    return 0xe;
}

void CCollisionComponent::OnEvent(int event, const void *)
{
    if (event == 10)
        m_unk_50 = false;
}

unsigned char CCollisionComponent::IsStatic()
{
    return m_componentCollision->m_unk_4;
}

void CCollisionComponent::InitDinamicCollision()
{
    if (m_componentCollision->m_unk_4)
        return;

    if (!m_gameObject->GetSceneNode()) {
        printf("assert %s failed(%d) %s\n", "m_pObject->GetSceneNode()", 0x12a,
               "/Developer/Gameloft/9mm/trunk/prj/MacOsx/../../src/Gameplay/Core/Components/CollisionComponent.cpp");
    }

    m_unk_58 = m_gameObject->GetSceneNode()->getSceneNodeFromUID("collision-node");
    if (!m_unk_58)
        m_unk_58 = m_gameObject->GetSceneNode();
}

void CCollisionComponent::RenderDebug()
{
    glitch::video::IVideoDriver *driver = (*g_00514658)->m_nullDriver;

    glitch::core::matrix4 identity(glitch::core::matrix4::E_CONSTRUCTOR_1);
    driver->setTransform(static_cast<glitch::video::E_TRANSFORMATION_STATE>(1), identity);
    driver->getDepthTestEnable();

    boost::intrusive_ptr<glitch::video::CMaterial> material =
        driver->m_unk_B4->getMaterialInstance(glitch::video::EMT_UNLIT_NON_TEXTURED, true);

    glitch::core::vector4d<float> color;
    color.X = 0.0f;
    color.Y = 1.0f;
    color.Z = 0.0f;
    color.W = 1.0f;

    unsigned short parameterId = material->m_unk_4->getParameterID(
        static_cast<glitch::video::E_SHADER_PARAMETER_TYPE>(6), 0);
    reinterpret_cast<CMaterialParameters *>(material.get())->setParameterCvt(parameterId, 0, color);

    driver->setMaterial(material,
        static_cast<const boost::intrusive_ptr<glitch::video::CVertexAttributeMap> *>(0));

    glitch::video::SColor white;
    white.c[0] = 0xff;
    white.c[1] = 0xff;
    white.c[2] = 0xff;
    white.c[3] = 0xff;

    for (unsigned int i = 0; i < m_unk_38.size(); ++i)
        driver->draw3DTriangle(m_unk_38[i], white);
}

void CCollisionComponent::SelectColTris(const glitch::core::line3df &line,
                                        std::vector<int> &triangles,
                                        bool filter)
{
    triangles.clear();

    if (m_componentCollision->m_unk_4) {
        m_triLooseOctTree->GetIntersTriangles(line, triangles);
        if (!filter)
            return;

        std::vector<int>::iterator write = triangles.begin();
        std::vector<int>::iterator read = triangles.begin();
        for (; read != triangles.end(); ++read) {
            if (IsSelectableCollision(m_unk_44[*read])) {
                *write = *read;
                ++write;
            }
        }
        triangles.erase(write, read);
        return;
    }

    float nearT;
    float farT;
    if (!m_unk_10.intersectsWithSegment(line, nearT, farT))
        return;

    for (int i = static_cast<int>(m_unk_38.size()) - 1; i >= 0; --i) {
        if (!filter || IsSelectableCollision(m_unk_44[i]))
            triangles.push_back(i);
    }
}

void CCollisionComponent::Update(int)
{
    UpdateDinamicCollision();
}

void CCollisionComponent::Init()
{
    if (!m_unk_C) {
        m_unk_A0 = 0;
        CZone *zone = m_gameObject->m_unk_CC;
        if (zone)
            m_unk_A0 = zone->m_unk_C8;

        const int collisionId = m_unk_A0;
        OnEvent(collisionId, 0);
        // InitDinamicCollision();
    }

    m_unk_50 = m_componentCollision->m_unk_5;
    if (m_gameObject->m_unk_7C == 0x195)
        m_unk_50 = false;

    if (m_gameObject->m_healthComponent)
        m_gameObject->m_healthComponent->m_unk_A0.AddComponent(this);

    // UpdateDinamicCollision();
    m_unk_C = true;
}

bool CCollisionComponent::CanBeParalyzed()
{
    return false;
}

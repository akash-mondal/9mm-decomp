#include "glitch/ps/PSConstants.h"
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
#include "glitch/core/vector3d.h"
#include "game/CMemoryStream.h"


extern glitch::IDevice *g_device;

template <>
std::vector<int>::iterator std::vector<int>::erase(
    std::vector<int>::iterator, std::vector<int>::iterator) ;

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
    return static_cast<unsigned char>(info.m_unk_C + 1) > 1;
}

bool CCollisionComponent::CanBeParalyzed()
{
    return false;
}

void CCollisionComponent::Init()
{
    if (!m_unk_C) {
        m_unk_A0 = 0;
        CZone *zone = m_gameObject->m_unk_CC;
        if (zone)
            m_unk_A0 = zone->m_unk_C8;

        CLevel::GetLevel()->m_collisionManager->AddCollisionObject(m_unk_A0, this);
        InitDinamicCollision();
    }

    m_unk_50 = m_componentCollision->m_unk_5;
    if (m_gameObject->m_unk_7C == 0x195)
        m_unk_50 = false;

    if (m_gameObject->m_healthComponent)
        m_gameObject->m_healthComponent->m_unk_A0.AddComponent(this);

    UpdateDinamicCollision();
    m_unk_C = true;
}

void CCollisionComponent::Update(int)
{
    UpdateDinamicCollision();
}

CCollisionComponent::CCollisionComponent(CGameObject *gameObject)
    : IComponent(gameObject), m_triLooseOctTree(0)
{
    m_unk_A0 = -1;
    m_unk_50 = false;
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
        for (; read != triangles.end(); read++) {
            if (IsSelectableCollision(m_unk_44[*read])) {
                *write = *read;
                ++write;
            }
        }
        triangles.erase(write, read);
        return;
    }

    {
        float farT;
        float nearT;
        if (!m_unk_10.intersectsWithSegment(line, nearT, farT))
            return;
    }

    if (filter) {
        for (int i = static_cast<int>(m_unk_38.size()) - 1; i >= 0; --i) {
            if (IsSelectableCollision(m_unk_44[i]))
                triangles.push_back(i);
        }
    } else {
        for (int i = static_cast<int>(m_unk_38.size()) - 1; i >= 0; --i)
            triangles.push_back(i);
    }
}

void CCollisionComponent::RenderDebug()
{
    glitch::video::IVideoDriver *driver = g_device->m_nullDriver;

    glitch::core::matrix4 identity;
    driver->setTransform(static_cast<glitch::video::E_TRANSFORMATION_STATE>(1), identity);
    driver->getDepthTestEnable();

    boost::intrusive_ptr<glitch::video::CMaterial> material =
        driver->m_unk_B4->getMaterialInstance(glitch::video::EMT_UNLIT_NON_TEXTURED, true);

    glitch::core::vector4d<float> color;
    color.X = 0.0f;
    color.Y = 1.0f;
    color.Z = 0.0f;
    color.W = 1.0f;

    unsigned short parameterId = material.get()->m_unk_4.get()->getParameterID(
        static_cast<glitch::video::E_SHADER_PARAMETER_TYPE>(6), 0);
    reinterpret_cast<CMaterialParameters *>(material.get())->setParameterCvt(parameterId, 0, color);

    driver->setMaterial(material,
        static_cast<const boost::intrusive_ptr<glitch::video::CVertexAttributeMap> *>(0));

    for (unsigned int i = 0; i < m_unk_38.size(); ++i)
        driver->draw3DTriangle(m_unk_38[i], glitch::video::SColor(0xff, 0xff, 0xff, 0xff));
}

CCollisionComponent::~CCollisionComponent()
{
    if (m_unk_A0 >= 0)
        CLevel::GetLevel()->m_collisionManager->RemoveCollisionObject(m_unk_A0, this);

    if (m_triLooseOctTree) {
        delete m_triLooseOctTree;
        m_triLooseOctTree = 0;
    }

    if (m_componentCollision && m_componentCollision != m_unk_8)
        delete m_componentCollision;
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

unsigned char CCollisionComponent::IsStatic()
{
    return m_componentCollision->m_unk_4;
}

void CCollisionComponent::OnEvent(int event, const void *)
{
    if (event == 10)
        m_unk_50 = false;
}

int CCollisionComponent::GetType() const
{
    return 0xe;
}

bool CCollisionComponent::IsCollisionEnabled() const
{
    bool enabled = false;
    if (m_unk_50) {
        if (!m_gameObject)
            enabled = true;
        else if (m_gameObject->IsVisible())
            enabled = m_gameObject->m_unk_13C;
    }
    return enabled;
}


static glitch::core::vector3df TransformPoint(
    const glitch::core::matrix4 &matrix,
    const glitch::core::vector3df &point)
{
    return glitch::core::vector3df(
        point.X * matrix.M[0] + point.Y * matrix.M[4] + point.Z * matrix.M[8] + matrix.M[12],
        point.X * matrix.M[1] + point.Y * matrix.M[5] + point.Z * matrix.M[9] + matrix.M[13],
        point.X * matrix.M[2] + point.Y * matrix.M[6] + point.Z * matrix.M[10] + matrix.M[14]);
}

static void ExpandBounds(glitch::core::aabbox3df &box, const glitch::core::vector3df &point)
{
    if (box.MaxEdge.X < point.X) box.MaxEdge.X = point.X;
    if (box.MaxEdge.Y < point.Y) box.MaxEdge.Y = point.Y;
    if (box.MaxEdge.Z < point.Z) box.MaxEdge.Z = point.Z;
    if (point.X < box.MinEdge.X) box.MinEdge.X = point.X;
    if (point.Y < box.MinEdge.Y) box.MinEdge.Y = point.Y;
    if (point.Z < box.MinEdge.Z) box.MinEdge.Z = point.Z;
}

void CCollisionComponent::UpdateDinamicCollision()
{
    if (m_componentCollision->m_unk_4 || !m_unk_58) {
        return;
    }

    m_unk_58->updateAbsolutePosition(false);
    const glitch::core::matrix4 &world = m_unk_58->getAbsoluteTransformation();

    if (world.definitelyIdentityMatrix && m_unk_5C.definitelyIdentityMatrix) {
        return;
    }

    bool changed = false;
    for (int i = 0; i < 16; ++i) {
        if (world.M[i] != m_unk_5C.M[i]) {
            changed = true;
            break;
        }
    }
    if (!changed) {
        return;
    }

    memcpy(&m_unk_5C, &world, 0x41);
    glitch::core::vector3df origin = m_unk_58->getAbsolutePosition();
    m_unk_10.MaxEdge = origin;
    m_unk_10.MinEdge = origin;

    unsigned int i = 0;
    for (std::vector<glitch::core::triangle3df>::const_iterator it = m_unk_2C.begin(); it != m_unk_2C.end(); ++it, ++i) {
        glitch::core::triangle3df transformed;
        transformed.pointA = TransformPoint(world, it->pointA);
        transformed.pointB = TransformPoint(world, it->pointB);
        transformed.pointC = TransformPoint(world, it->pointC);

        ExpandBounds(m_unk_10, transformed.pointA);
        ExpandBounds(m_unk_10, transformed.pointB);
        ExpandBounds(m_unk_10, transformed.pointC);

        m_unk_38[i] = transformed;
        glitch::core::vector3df normal = transformed.getNormal();
        m_unk_44[i].m_unk_0 = normal;
    }
}

// CCollisionComponent_h1.cpp


void CCollisionComponent::Load(CMemoryStream *stream)
{
    m_unk_10.reset(m_gameObject->m_unk_58);

    if (stream) {
        m_componentCollision = new CComponentCollision();
        m_componentCollision->Load(stream);

        glitch::core::matrix4 transform(glitch::core::matrix4::EM4CONST_IDENTITY);
        transform.setRotationDegrees(m_gameObject->m_unk_64);
        transform.postScale(m_gameObject->m_scale);
        const glitch::core::vector3df &position = m_gameObject->m_unk_58;
        transform.definitelyIdentityMatrix = false;
        transform.setTranslation(position);

        m_unk_38.reserve(m_componentCollision->m_unk_18);
        m_unk_44.reserve(m_componentCollision->m_unk_18);
        if (!m_componentCollision->m_unk_4)
            m_unk_2C.reserve(m_componentCollision->m_unk_18);

        for (int i = 0; i < m_componentCollision->m_unk_18; ++i) {
            glitch::core::triangle3df triangle;
            SCollisionTriangleInfo info;
            triangle.pointA.X = stream->ReadFloat();
            triangle.pointA.Y = stream->ReadFloat();
            triangle.pointA.Z = stream->ReadFloat();
            triangle.pointB.X = stream->ReadFloat();
            triangle.pointB.Y = stream->ReadFloat();
            triangle.pointB.Z = stream->ReadFloat();
            triangle.pointC.X = stream->ReadFloat();
            triangle.pointC.Y = stream->ReadFloat();
            triangle.pointC.Z = stream->ReadFloat();

            info.m_unk_C = stream->ReadChar();

            if (!m_componentCollision->m_unk_4)
                m_unk_2C.push_back(triangle);

            transform.transformVect(triangle.pointA);
            transform.transformVect(triangle.pointB);
            transform.transformVect(triangle.pointC);
            m_unk_38.push_back(triangle);

            info.m_unk_0 = triangle.getNormal();
            m_unk_44.push_back(info);

            m_unk_10.addInternalPoint(triangle.pointA);
            m_unk_10.addInternalPoint(triangle.pointB);
            m_unk_10.addInternalPoint(triangle.pointC);
        }

        if (m_componentCollision->m_unk_4) {
            m_triLooseOctTree = new CTriLooseOctTree();
            m_triLooseOctTree->SetTriangles(m_unk_38);
        }
    } else {
        printf("assert %s failed(%d) %s\n", "0 && \"No Golbal Collision Component Please !!!\"",
               0x8b,
               "/Developer/Gameloft/9mm/trunk/prj/MacOsx/../../src/Gameplay/Core/Components/CollisionComponent.cpp");
    }
}

void CCollisionComponent::SelectColTris(const glitch::core::aabbox3df &box,
                                        std::vector<int> &triangles,
                                        bool filter)
{
    triangles.clear();

    if (m_componentCollision->m_unk_4) {
        m_triLooseOctTree->GetIntersTriangles(box, triangles);
        if (!filter)
            return;

        std::vector<int>::iterator write = triangles.begin();
        std::vector<int>::iterator read = triangles.begin();
        for (; read != triangles.end(); read++) {
            if (IsSelectableCollision(m_unk_44[*read])) {
                *write = *read;
                ++write;
            }
        }
        triangles.erase(write, read);
        return;
    }

    if (!m_unk_10.intersectsWithBox(box))
        return;

    if (filter) {
        for (int i = static_cast<int>(m_unk_38.size()) - 1; i >= 0; --i) {
            if (IsSelectableCollision(m_unk_44[i]))
                triangles.push_back(i);
        }
    } else {
        for (int i = static_cast<int>(m_unk_38.size()) - 1; i >= 0; --i)
            triangles.push_back(i);
    }
}

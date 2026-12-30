#include "game/CComponentTargetable.h"
#include "functions.h"
#include "globals.h"
#include "game/CContainerCapsule.h"
#include "game/CMemoryStream.h"
#include "game/CCollisionBodyCapsule.h"
#include "glitch/scene/SViewFrustum.h"
#include "game/Capsule.h"
#include "game/CCollisionBodySphere.h"
#include "game/CGameObject.h"
#include "game/Sphere.h"
#include "glitch/core/CMatrix4.h"
#include "glitch/core/quaternion.h"
#include "glitch/scene/ISceneNode.h"
#include "game/EvBulletHit.h"
#include "game/CCollisionBody.h"
#include "game/CTargetableComponent.h"
#include "game/CEffectComponent.h"
#include "game/CGameSettings.h"
#include "game/CFpsParticleSizeAffector.h"
#include "game/CHealthComponent.h"
#include "game/MpManager.h"
#include "game/MpPlayer.h"
#include "glitch/core/vector3d.h"
#include "game/CLevel.h"
#include "game/EvGeneric.h"
#include "game/GlobalEventManager.h"

static MpManager *GetMpManager()
{
    if (!MpManager::Singleton) {
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 110,
               "../../src/MultiplayerManager/MpManager.h");
    }
    return MpManager::Singleton;
}
const glitch::scene::ISceneNode *GetColladaNodeFromVisualScene(
    const char *, const glitch::scene::ISceneNode *);
template <size_t N>
static inline bool EventNameEquals(const char *name, const char (&expected)[N])
{
    for (size_t index = 0; index < N; ++index) {
        if (name[index] != expected[index])
            return false;
    }
    return true;
}

CComponentTargetable::~CComponentTargetable()
{
}

void CContainerCapsule::Load(CMemoryStream *stream)
{
    m_unk_0 = stream->ReadFloat();
    m_unk_4 = stream->ReadFloat();
    m_unk_8 = stream->ReadFloat();
    m_unk_C = stream->ReadFloat();
    m_unk_10 = stream->ReadFloat();
    m_unk_14 = stream->ReadFloat();
    m_unk_18 = stream->ReadFloat();
    m_unk_1C = stream->ReadFloat();
    m_unk_20 = stream->ReadFloat();
    m_unk_24 = stream->ReadFloat();
    stream->ReadString(m_unk_28);
    m_unk_2C = stream->ReadInt();
}

glitch::core::vector3df CCollisionBodyCapsule::GetCenter()
{
    float amount = m_capsule.m_unk_8;
    float amount2 = m_capsule.m_unk_C.Z;
    float amount3 = m_capsule.m_unk_4;
    float amount4 = m_capsule.m_unk_C.Y;
    return glitch::core::vector3df((m_capsule.m_unk_0 + m_capsule.m_unk_C.X) * 0.5f, (amount3 + amount4) * 0.5f, (amount + amount2) * 0.5f);
}

glitch::core::vector3df CCollisionBodySphere::GetCenter()
{
    return m_capsule.m_unk_C;
}

int EvBulletHit::GetSize() const
{
    return 0xc;
}

float CCollisionBodyCapsule::GetRadius()
{
    return m_capsule.m_unk_18;
}

bool CCollisionBodyCapsule::GetType()
{
    return 1;
}

float CCollisionBodySphere::GetHeight()
{
    return m_capsule.m_unk_18;
}

float CCollisionBodySphere::GetRadius()
{
    return m_capsule.m_unk_18;
}

bool CCollisionBodySphere::GetType()
{
    return false;
}

void CCollisionBody::SetParentNode(glitch::scene::ISceneNode *value)
{
    m_parentSceneNode = value;
}

glitch::scene::ISceneNode *CCollisionBody::GetParentSceneNode() const
{
    return m_parentSceneNode;
}

void CTargetableComponent::Load(CMemoryStream *stream)
{
    if (stream) {
        m_componentTargetable = new CComponentTargetable();
        m_componentTargetable->Load(stream);
    } else {
        m_componentTargetable = static_cast<CComponentTargetable *>(IComponent::m_unk_8);
    }

    if (!m_componentTargetable) {
        printf("assert %s failed(%d) %s\n", "m_pLocalTemplate", 0x7c,
               "/Developer/Gameloft/9mm/trunk/prj/MacOsx/../../src/Gameplay/Core/Components/TargetableComponent.cpp");
    }

    m_unk_44 = new CFpsParticleSizeAffector(300.0f, 300.0f, 0, 0.0f, 1.0f);
    m_unk_48 = new CFpsParticleSizeAffector(200.0f, 200.0f, 0, 0.0f, 1.0f);
}

bool CTargetableComponent::IsTargetableBy(CGameObject *other)
{
    if (m_gameObject == other) {
        return false;
    }

    for (CGameObject *parent = reinterpret_cast<CGameObject *>(other->m_unk_48);
         parent != NULL;
         parent = reinterpret_cast<CGameObject *>(parent->m_unk_48)) {
        if (parent == m_gameObject) {
            return false;
        }
    }

    if (GetMpManager()->IsMultiplayerGame() && GetMpManager()->IsServer()) {
        MpPlayer *otherPlayer = GetMpManager()->GetMpPlayer(other);
        MpPlayer *selfPlayer = GetMpManager()->GetMpPlayer(m_gameObject);
        if (otherPlayer && selfPlayer &&
            GetMpManager()->IsTeamGame() &&
            !GetMpManager()->m_unk_24) {
            return otherPlayer->m_unk_18 != selfPlayer->m_unk_18;
        }
    }

    return true;
}

void CTargetableComponent::Init()
{
    if (!m_unk_C) {
        m_unk_24 = m_componentTargetable->m_unk_4;
        std::vector<CContainerCapsule> &capsules = m_componentTargetable->m_unk_C;

        for (int i = 0; i < static_cast<int>(capsules.size()); ++i) {
            CContainerCapsule &cap = capsules[i];
            if (cap.m_unk_2C != m_unk_50) {
                continue;
            }

            CCollisionBody *body = NULL;
            if (cap.m_unk_0 == 0.0f) {
                CCollisionBodySphere *sphere = new CCollisionBodySphere(cap.m_unk_4);
                glitch::scene::ISceneNode *rootNode = m_gameObject->GetSceneNode();
                if (rootNode && !cap.m_unk_28.empty()) {
                    glitch::scene::ISceneNode *bone =
                        rootNode->getSceneNodeFromName(cap.m_unk_28.c_str());
                    if (bone) {
                        sphere->SetParentNode(bone);
                    }
                } else {
                    sphere->m_unk_2C = cap.m_unk_8;
                    sphere->m_unk_30 = cap.m_unk_C;
                    sphere->m_unk_34 = cap.m_unk_10;
                }
                sphere->m_unk_4 = cap.m_unk_20;
                sphere->m_unk_8 = cap.m_unk_24;
                sphere->Update(m_gameObject);
                body = sphere;
            } else {
                CCollisionBodyCapsule *capsule = new CCollisionBodyCapsule(cap.m_unk_4);
                glitch::scene::ISceneNode *rootNode = m_gameObject->GetSceneNode();
                bool attached = false;
                if (rootNode && !cap.m_unk_28.empty()) {
                    glitch::scene::ISceneNode *bone =
                        rootNode->getSceneNodeFromName(cap.m_unk_28.c_str());
                    if (bone) {
                        capsule->SetParentNode(bone);
                        attached = true;
                    }
                }

                float halfLen = cap.m_unk_0 * 0.5f;
                capsule->m_unk_2C = -0.0f;
                capsule->m_unk_30 = -0.0f;
                capsule->m_unk_34 = -halfLen;
                capsule->m_unk_38 = 0.0f;
                capsule->m_unk_3C = 0.0f;
                capsule->m_unk_40 = halfLen;

                if (!attached) {
                    const glitch::core::vector3df &pos =
                        *reinterpret_cast<const glitch::core::vector3df *>(&cap.m_unk_8);
                    const glitch::core::vector3df &rot =
                        *reinterpret_cast<const glitch::core::vector3df *>(&cap.m_unk_14);
                    capsule->SetTransform(pos, rot);
                }

                capsule->m_capsule.m_unk_18 = cap.m_unk_4;
                capsule->m_unk_4 = cap.m_unk_20;
                capsule->m_unk_8 = cap.m_unk_24;
                capsule->Update(m_gameObject);
                body = capsule;
            }

            m_unk_18.push_back(body);
        }
    }

    m_unk_C = 1;
    m_gameObject->m_componentListenerArray.AddComponent(this);
    if (m_gameObject->m_healthComponent) {
        m_gameObject->m_healthComponent->m_unk_A0.AddComponent(this);
    }

    m_unk_25 = true;
    Enable(true);
    m_gameObject->attach(0x1c, this);
    CommonInit();
}

void CCollisionBodyCapsule::SetTransform(
    const glitch::core::vector3df &position,
    const glitch::core::vector3df &rotation)
{
    const float degreesToRadians = 0.017453292f;
    m_quaternion.set(rotation.X * degreesToRadians,
                     rotation.Y * degreesToRadians,
                     rotation.Z * degreesToRadians);
    const glitch::core::matrix4 matrix = m_quaternion.getMatrix();

    const float positionX = position.X;
    const float positionY = position.Y;
    const float positionZ = position.Z;
    const float x1 = m_unk_2C;
    const float y1 = m_unk_30;
    const float z1 = m_unk_34;

    m_unk_2C = x1 * matrix.M[0] + y1 * matrix.M[4] + z1 * matrix.M[8] + positionX;
    m_unk_30 = x1 * matrix.M[1] + y1 * matrix.M[5] + z1 * matrix.M[9] + positionY;
    m_unk_34 = x1 * matrix.M[2] + y1 * matrix.M[6] + z1 * matrix.M[10] + positionZ;

    const float x2 = m_unk_38;
    const float y2 = m_unk_3C;
    const float z2 = m_unk_40;

    m_unk_38 = x2 * matrix.M[0] + y2 * matrix.M[4] + z2 * matrix.M[8] + positionX;
    m_unk_3C = x2 * matrix.M[1] + y2 * matrix.M[5] + z2 * matrix.M[9] + positionY;
    m_unk_40 = x2 * matrix.M[2] + y2 * matrix.M[6] + z2 * matrix.M[10] + positionZ;
}

void CCollisionBodySphere::Update(CGameObject *gameObject)
{
    if (m_parentSceneNode != nullptr) {
        m_capsule.m_unk_C = m_parentSceneNode->getAbsolutePosition();
        return;
    }

    glitch::core::quaternion rotation = { 0.0f, 0.0f, 0.0f, 1.0f };
    gameObject->GetQuaternionRotation(rotation);
    const glitch::core::matrix4 matrix = rotation.getMatrix();

    glitch::core::vector3df center;
    center.X = m_unk_2C * matrix.M[0] + m_unk_30 * matrix.M[4]
        + m_unk_34 * matrix.M[8] + matrix.M[12];
    center.Y = m_unk_2C * matrix.M[1] + m_unk_30 * matrix.M[5]
        + m_unk_34 * matrix.M[9] + matrix.M[13];
    center.Z = m_unk_2C * matrix.M[2] + m_unk_30 * matrix.M[6]
        + m_unk_34 * matrix.M[10] + matrix.M[14];

    m_capsule.m_unk_C.X = center.X + m_capsule.m_unk_0 + gameObject->m_unk_58.X;
    m_capsule.m_unk_C.Y = center.Y + m_capsule.m_unk_4 + gameObject->m_unk_58.Y;
    m_capsule.m_unk_C.Z = center.Z + m_capsule.m_unk_8 + gameObject->m_unk_58.Z;
}

void CCollisionBodyCapsule::Update(CGameObject *gameObject)
{
    if (m_parentSceneNode != nullptr) {
        const glitch::core::matrix4 &matrix = m_parentSceneNode->getAbsoluteTransformation();
        const float x1 = m_unk_2C;
        const float y1 = m_unk_30;
        const float z1 = m_unk_34;
        const float x2 = m_unk_38;
        const float y2 = m_unk_3C;

        m_capsule.m_unk_0 = x1 * matrix.M[0] + y1 * matrix.M[4] + z1 * matrix.M[8] + matrix.M[12];
        m_capsule.m_unk_4 = x1 * matrix.M[1] + y1 * matrix.M[5] + z1 * matrix.M[9] + matrix.M[13];
        m_capsule.m_unk_8 = x1 * matrix.M[2] + y1 * matrix.M[6] + z1 * matrix.M[10] + matrix.M[14];

        const float z2 = m_unk_40;
        m_capsule.m_unk_C.X = x2 * matrix.M[0] + y2 * matrix.M[4] + z2 * matrix.M[8] + matrix.M[12];
        m_capsule.m_unk_C.Y = x2 * matrix.M[1] + y2 * matrix.M[5] + z2 * matrix.M[9] + matrix.M[13];
        m_capsule.m_unk_C.Z = x2 * matrix.M[2] + y2 * matrix.M[6] + z2 * matrix.M[10] + matrix.M[14];
        return;
    }

    glitch::core::quaternion rotation = { 0.0f, 0.0f, 0.0f, 1.0f };
    gameObject->GetQuaternionRotation(rotation);
    const glitch::core::matrix4 matrix = rotation.getMatrix();

    const float x1 = m_unk_2C;
    const float y1 = m_unk_30;
    const float z1 = m_unk_34;
    const float x2 = m_unk_38;
    const float y2 = m_unk_3C;

    m_capsule.m_unk_0 = x1 * matrix.M[0] + y1 * matrix.M[4] + z1 * matrix.M[8] + matrix.M[12] + gameObject->m_unk_58.X;
    m_capsule.m_unk_4 = x1 * matrix.M[1] + y1 * matrix.M[5] + z1 * matrix.M[9] + matrix.M[13] + gameObject->m_unk_58.Y;
    m_capsule.m_unk_8 = x1 * matrix.M[2] + y1 * matrix.M[6] + z1 * matrix.M[10] + matrix.M[14] + gameObject->m_unk_58.Z;

    const float z2 = m_unk_40;
    m_capsule.m_unk_C.X = x2 * matrix.M[0] + y2 * matrix.M[4] + z2 * matrix.M[8] + matrix.M[12] + gameObject->m_unk_58.X;
    m_capsule.m_unk_C.Y = x2 * matrix.M[1] + y2 * matrix.M[5] + z2 * matrix.M[9] + matrix.M[13] + gameObject->m_unk_58.Y;
    m_capsule.m_unk_C.Z = x2 * matrix.M[2] + y2 * matrix.M[6] + z2 * matrix.M[10] + matrix.M[14] + gameObject->m_unk_58.Z;
}

void CTargetableComponent::ModifyEffectForLargerBlood(CEffectComponent *effect, int type)
{
    if (type == 3) {
        if (!m_unk_4C) {
            effect->AddAffector(m_unk_44);
            m_unk_4C = true;
        }
    } else {
        if (m_unk_4C) {
            effect->RemoveAffector(m_unk_44);
            m_unk_4C = false;
        }

        if (!(0 != CGameSettings::Singleton))
            printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x35,
                   "../../src/GameSettings.h");

        if (CGameSettings::Singleton->m_unk_C && !m_unk_4D) {
            effect->AddAffector(m_unk_48);
            m_unk_4D = true;
            return;
        }
    }

    if (!(0 != CGameSettings::Singleton))
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x35,
               "../../src/GameSettings.h");

    if (!CGameSettings::Singleton->m_unk_C && m_unk_4D) {
        effect->RemoveAffector(m_unk_48);
        m_unk_4D = false;
    }
}

void CTargetableComponent::Update(int delta)
{
    for (std::vector<CCollisionBody *>::iterator it = m_unk_18.begin();
         it != m_unk_18.end(); ++it) {
        CCollisionBody *body = *it;
        body->Update(m_gameObject);
    }

    m_unk_34 -= delta;
}

void CTargetableComponent::OnEvent(int event, const void *data)
{
    if (event == 10) {
        EvGeneric raisedEvent;
        raisedEvent.m_unk_4 = 0x20;
        if (!GlobalEventManager::Singleton) {
            printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x6b,
                   "../../src/Gameplay/Core/EventsManager/EventManager.h");
        }
        GlobalEventManager::Singleton->raiseSync(raisedEvent);
        return;
    }

    if (event != 0xE)
        return;

    const char *const *values = reinterpret_cast<const char *const *>(data);
    if (!EventNameEquals(values[0], "targetable"))
        return;

    if (EventNameEquals(values[1], "enable"))
        m_unk_24 = true;
    else if (EventNameEquals(values[1], "disable"))
        m_unk_24 = false;
}

CTargetableComponent::CTargetableComponent(CGameObject *gameObject)
    : IComponent(gameObject)
    , IEventRecv()
    , m_componentTargetable(0)
    , m_unk_24(false)
    , m_unk_26(false)
    , m_unk_27(false)
    , m_unk_28(-1)
    , m_sceneNode(0)
    , m_unk_30(-1)
    , m_unk_34(-1)
    , m_unk_44(0)
    , m_unk_48(0)
    , m_unk_4C(false)
    , m_unk_4D(false)
    , m_unk_50(0)
{
    m_unk_38.reserve(0x32);
}

void CTargetableComponent::ReInit()
{
    m_unk_24 = m_componentTargetable->m_unk_4;
    Enable(true);
    CommonInit();
}

void CTargetableComponent::CommonInit()
{
    if (!m_componentTargetable->m_unk_20.empty()) {
        m_unk_27 = true;
        m_unk_30 = CLevel::GetLevel()->GetPoolIndexForEffect(
            m_componentTargetable->m_unk_20.c_str());
    }

    if (!m_componentTargetable->m_unk_18.empty()) {
        m_unk_26 = true;
        m_unk_28 = CLevel::GetLevel()->GetPoolIndexForEffect(
            m_componentTargetable->m_unk_18.c_str());
        if (m_gameObject->GetSceneNode()) {
            m_sceneNode = GetColladaNodeFromVisualScene(
                m_componentTargetable->m_unk_1C.c_str(),
                m_gameObject->GetSceneNode());
        } else {
            m_sceneNode = 0;
        }
    }

    m_unk_25 = m_componentTargetable->m_unk_5;
    m_unk_34 = -1;
    m_unk_4C = false;
}

bool CCollisionBodySphere::CheckCollisionWithRay(
    const Capsule &ray,
    glitch::core::vector3df &intersection,
    glitch::core::vector3df &normal) const
{
    const Sphere &sphere = reinterpret_cast<const Sphere &>(m_capsule.m_unk_C);
    return ray.TestSphereIntersection(sphere, intersection, normal);
}

bool CCollisionBodySphere::CheckCollisionWithFrustum(
    const glitch::scene::SViewFrustum &frustum,
    glitch::core::vector3df &intersection) const
{
    const Sphere &sphere = reinterpret_cast<const Sphere &>(m_capsule.m_unk_C);
    return sphere.TestFrustumIntersection(frustum, intersection);
}

CCollisionBodySphere::~CCollisionBodySphere()
{
}

CCollisionBodyCapsule::~CCollisionBodyCapsule()
{
}

bool CCollisionBodyCapsule::CheckCollisionWithRay(const Capsule &capsule, glitch::core::vector3df &vector3df2, glitch::core::vector3df &vector3df3) const
{
    return capsule.TestCapsuleIntersection(m_capsule, vector3df2, vector3df3);
}

bool CCollisionBodyCapsule::CheckCollisionWithFrustum(const glitch::scene::SViewFrustum &viewFrustum, glitch::core::vector3df &vector3df2) const
{
    return m_capsule.TestFrustumIntersection(viewFrustum, vector3df2);
}

bool CTargetableComponent::IsNonHumanEnemy() const
{
    return m_componentTargetable->m_unk_7;
}

unsigned char CTargetableComponent::IsTargetableForPlayer() const
{
    if (m_componentTargetable)
        return m_componentTargetable->m_unk_5;
    return 1;
}

bool CTargetableComponent::IsFriendly() const
{
    return m_componentTargetable->m_unk_6;
}

CCollisionBodySphere::CCollisionBodySphere(float radius)
{
    m_unk_4 = 1.0f;
    m_unk_8 = 1.0f;
    m_parentSceneNode = nullptr;
    m_capsule.m_unk_0 = 0.0f;
    m_capsule.m_unk_4 = 0.0f;
    m_capsule.m_unk_8 = 0.0f;
    m_capsule.m_unk_C = glitch::core::vector3df(0.0f, 0.0f, 0.0f);
    m_capsule.m_unk_18 = radius;
    m_unk_2C = 0.0f;
    m_unk_30 = 0.0f;
    m_unk_34 = 0.0f;
}

void CTargetableComponent::ReinitCollisionBodies(int, float)
{
}

int CTargetableComponent::GetType() const
{
    return 0x12;
}

void CTargetableComponent::ResetComponent()
{
}


CTargetableComponent::~CTargetableComponent()
{
    if (m_unk_48) {
        m_unk_48->drop();
        m_unk_48 = 0;
    }
    if (m_unk_44) {
        m_unk_44->drop();
        m_unk_44 = 0;
    }

    for (std::vector<CCollisionBody *>::iterator it = m_unk_18.begin();
         it != m_unk_18.end(); ++it) {
        CCollisionBody *body = *it;
        if (body)
            delete body;
    }
    m_unk_18.clear();

    if (m_componentTargetable && m_componentTargetable != m_unk_8)
        delete m_componentTargetable;
}
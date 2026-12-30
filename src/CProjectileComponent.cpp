#include "game/CProjectileComponent.h"
#include "game/CAnimationComponent.h"
#include "game/CComponentProjectile.h"
#include "game/CContainerSounds.h"
#include "game/CGameObject.h"
#include "game/CMemoryStream.h"
#include "game/EvBulletHit.h"
#include "game/GlobalEventManager.h"

const glitch::scene::ISceneNode *GetColladaNodeFromVisualScene(const char *, const glitch::scene::ISceneNode *);

extern void *g_00522388;
extern void *g_005223d0;
extern void *g_005223e0;

void CProjectileComponent::Init()
{
    ReInit();
}

int CProjectileComponent::GetType() const
{
    return 0x1c;
}

void CProjectileComponent::onEvent(const IEvent *event, const EventManager *)
{
    if (event->m_unk_4 != EVENT_BULLET_HIT)
        return;

    const EvBulletHit *hit = static_cast<const EvBulletHit *>(event);
    if (hit->m_shooter == IComponent::m_gameObject)
        Die();
}

void CProjectileComponent::OnEvent(int event, const void *)
{
    if (event != 0)
        return;
    if (IComponent::m_gameObject->m_animationComponent == 0)
        return;

    IComponent::m_gameObject->m_animationComponent->m_unk_170.RemoveComponent(this);
    IComponent::m_gameObject->m_animationComponent->PlayAnimation(m_unk_80, 0);

    CAnimationComponent *animation = IComponent::m_gameObject->m_animationComponent;
    int controller = animation->m_unk_14;
    if (controller) {
        float oldSpeed = animation->m_unk_30;
        animation->m_unk_30 = 1.0f;
        if (oldSpeed < 0.0f)
            animation->m_unk_3C = animation->m_unk_24 - 1 - animation->m_unk_3C;
    }

    animation = IComponent::m_gameObject->m_animationComponent;
    controller = animation->m_unk_14;
    if (controller)
        animation->m_unk_34 = true;
}

CProjectileComponent::CProjectileComponent(CGameObject *gameObject)
    : IComponent(gameObject), CBullet(), IEventRecv()
{
    *reinterpret_cast<void **>(this) = &g_00522388;
    *reinterpret_cast<void **>(static_cast<CBullet *>(this)) = &g_005223d0;
    *reinterpret_cast<void **>(static_cast<IEventRecv *>(this)) = &g_005223e0;

    m_component = 0;
    m_unk_84.X = 0.0f;
    m_unk_84.Y = 0.0f;
    m_unk_84.Z = 0.0f;
    m_unk_90 = false;

    if (!GlobalEventManager::Singleton) {
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x6b,
               "../../src/Gameplay/Core/EventsManager/EventManager.h");
    }
    GlobalEventManager::Singleton->attach(EVENT_BULLET_HIT, this);
}

void CProjectileComponent::ReInit()
{
    m_component = IComponent::m_gameObject->GetComponent(0x47);

    if (IComponent::m_gameObject->m_animationComponent != 0) {
        m_unk_7C = IComponent::m_gameObject->m_animationComponent->GetAnimnationIdFromName(
            m_componentProjectile->m_unk_1C.c_str());
        m_unk_80 = IComponent::m_gameObject->m_animationComponent->GetAnimnationIdFromName(
            m_componentProjectile->m_unk_20.c_str());
    }

    m_unk_94 = 0;
    CProjectileComponent::m_gameObject = 0;
    m_sceneNode = 0;

    if (m_componentProjectile->m_unk_3C) {
        m_sceneNode = GetColladaNodeFromVisualScene(
            m_componentProjectile->m_unk_44.c_str(),
            IComponent::m_gameObject->GetSceneNode());
    }

    const int soundCount = static_cast<int>(m_componentProjectile->m_unk_30.size());
    m_unk_A0.clear();
    for (int i = 0; i < soundCount; ++i) {
        m_unk_A0.push_back(
            m_componentProjectile->m_unk_30[i].m_unk_0.c_str());
    }
}

CProjectileComponent::~CProjectileComponent()
{
    *reinterpret_cast<void **>(this) = &g_00522388;
    *reinterpret_cast<void **>(static_cast<CBullet *>(this)) = &g_005223d0;
    *reinterpret_cast<void **>(static_cast<IEventRecv *>(this)) = &g_005223e0;

    if (!GlobalEventManager::Singleton) {
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x6b,
               "../../src/Gameplay/Core/EventsManager/EventManager.h");
    }
    GlobalEventManager::Singleton->detach(EVENT_BULLET_HIT, this);

    if (m_componentProjectile != 0 && m_componentProjectile != IComponent::m_unk_8)
        delete m_componentProjectile;
}

void CProjectileComponent::Load(CMemoryStream *stream)
{
    if (stream != 0) {
        m_componentProjectile = new CComponentProjectile();
        m_componentProjectile->Load(stream);
        return;
    }

    m_componentProjectile = static_cast<CComponentProjectile *>(IComponent::m_unk_8);
}

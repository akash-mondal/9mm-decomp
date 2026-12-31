#include "game/CComponentProjectile.h"
#include "game/CContainerSounds.h"
#include "game/CMemoryStream.h"
#include "game/CProjectileComponent.h"
#include "game/CAnimationComponent.h"
#include "game/CGameObject.h"
#include "game/EvBulletHit.h"
#include "game/GlobalEventManager.h"
#include "game/CEffectComponent.h"
#include "game/C9mmSceneManager.h"
#include "game/CGlobalRootSceneNode.h"
#include "game/CLevel.h"
#include "game/EvBulletTravel.h"
#include "game/ILevelPool.h"
#include "game/VoxSoundManager.h"
#include "glitch/scene/ISceneNode.h"
#include <cstdio>

template <>
void std::vector<CContainerSounds>::push_back(const CContainerSounds &) ;
const glitch::scene::ISceneNode *GetColladaNodeFromVisualScene(const char *, const glitch::scene::ISceneNode *);
extern int random(int maxVal);
extern C9mmSceneManager *g_sceneManager;
static inline void assertSingleton(const void *singleton, const char *file, int line)
{
    if (!singleton) {
        std::printf("assert %s failed(%d) %s\n", "0 != Singleton", line, file);
    }
}

void CComponentProjectile::Load(CMemoryStream *stream)
{
    m_unk_4 = stream->ReadChar() != '\0';
    m_unk_8 = stream->ReadFloat();
    m_unk_C = stream->ReadInt();
    m_unk_10 = stream->ReadInt();
    m_unk_14 = stream->ReadInt();
    m_unk_18 = stream->ReadInt();
    stream->ReadString(m_unk_1C);
    stream->ReadString(m_unk_20);
    m_unk_24 = stream->ReadFloat();
    m_unk_28 = stream->ReadFloat();
    stream->ReadString(m_unk_2C);

    int soundCount = stream->ReadInt();
    m_unk_30.clear();
    for (int i = 0; i < soundCount; ++i)
    {
        m_unk_30.push_back(CContainerSounds());
        stream->ReadString(m_unk_30.back().m_unk_0);
    }

    m_unk_3C = stream->ReadChar() != '\0';
    stream->ReadString(m_unk_40);
    stream->ReadString(m_unk_44);
    m_unk_48 = stream->ReadFloat();
}

inline CComponentProjectile::CComponentProjectile() throw() {}
DEFINED_IN_HEADER(CComponentProjectile::~CComponentProjectile() {})

void CProjectileComponent::Load(CMemoryStream *stream)
{
    if (stream != 0) {
        m_componentProjectile = new CComponentProjectile();
        m_componentProjectile->Load(stream);
        return;
    }

    m_componentProjectile = static_cast<CComponentProjectile *>(IComponent::m_unk_8);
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
    for (int i = 0; i != soundCount; ++i) {
        m_unk_A0.push_back(
            m_componentProjectile->m_unk_30[i].m_unk_0.c_str());
    }
}

CProjectileComponent::CProjectileComponent(CGameObject *gameObject)
    : IComponent(gameObject)
    , CBullet()
    , IEventRecv()
    , m_component(0)
    , m_unk_84(0.0f, 0.0f, 0.0f)
    , m_unk_90(false)
{
    if (!GlobalEventManager::Singleton) {
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x6b,
               "../../src/Gameplay/Core/EventsManager/EventManager.h");
    }
    GlobalEventManager::Singleton->attach(EVENT_BULLET_HIT, this);
}

void CProjectileComponent::OnEvent(int event, const void *)
{
    if (event != 0 || IComponent::m_gameObject->m_animationComponent == 0)
        return;

    IComponent::m_gameObject->m_animationComponent->m_unk_170.RemoveComponent(this);
    IComponent::m_gameObject->m_animationComponent->PlayAnimation(m_unk_80, 0);

    CAnimationComponent *animation = IComponent::m_gameObject->m_animationComponent;
    if (animation->m_unk_14) {
        float oldSpeed = animation->m_controllers[0].m_unk_30;
        animation->m_controllers[0].m_unk_30 = 1.0f;
        if (oldSpeed < 0.0f)
            animation->m_controllers[0].m_unk_3C = animation->m_controllers[0].m_unk_24 - 1 - animation->m_controllers[0].m_unk_3C;
    }

    animation = IComponent::m_gameObject->m_animationComponent;
    if (animation->m_unk_14)
        animation->m_controllers[0].m_unk_34 = true;
}

void CProjectileComponent::Die()
{
    IComponent::m_gameObject->SetVisible(false);
    IComponent::m_gameObject->ReqInvalidate();

    if (m_gameObject) {
        m_gameObject->ReqInvalidate();
        m_gameObject->GetSceneNode()->remove();
        m_gameObject = 0;
    }

    size_t nameLen = m_componentProjectile->m_unk_2C.size();
    if (!nameLen) {
        return;
    }
    const char *effectName = m_componentProjectile->m_unk_2C.c_str();

    int poolIdx = reinterpret_cast<ILevelPool *>(CLevel::GetLevel())->GetPoolIndexForEffect(effectName);
    CGameObject *effectObj = static_cast<CGameObject *>(
        reinterpret_cast<ILevelPool *>(CLevel::GetLevel())->GetElementById(poolIdx, true, false));
    glitch::scene::ISceneNode *rootNode = g_sceneManager->m_globalRootSceneNode;
    rootNode->addChild(effectObj->GetSceneNode());
    effectObj->SetVisible(true);
    effectObj->SetPosition(IComponent::m_gameObject->m_unk_58);

    CEffectComponent *effectComp = static_cast<CEffectComponent *>(effectObj->GetComponent(0x47));
    effectComp->SetVisible(true);
    effectComp->Restart(false);

    int soundCount = static_cast<int>(m_unk_A0.size());
    if (soundCount != 0) {
        int idx = random(soundCount);
        const char *soundName;
        CGameObject *owner = IComponent::m_gameObject;
        soundName = m_unk_A0[idx];
        assertSingleton(VoxSoundManager::Singleton, "../../src/IO/Audio/VoxSoundManager.h", 0x3d);
        VoxSoundManager::Singleton->Play(soundName, owner->m_unk_58, 0, false);
    }
}

int CProjectileComponent::GetType() const
{
    return 0x1c;
}

void CProjectileComponent::Init()
{
    ReInit();
}


void CProjectileComponent::onEvent(const IEvent *event, const EventManager *)
{
    if (event->m_unk_4 != EVENT_BULLET_HIT)
        return;

    const EvBulletHit *hit = static_cast<const EvBulletHit *>(event);
    if (hit->m_shooter == IComponent::m_gameObject)
        Die();
}

CProjectileComponent::~CProjectileComponent()
{
    if (!GlobalEventManager::Singleton) {
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x6b,
               "../../src/Gameplay/Core/EventsManager/EventManager.h");
    }
    GlobalEventManager::Singleton->detach(EVENT_BULLET_HIT, this);

    if (m_componentProjectile != 0 && m_componentProjectile != IComponent::m_unk_8)
        delete m_componentProjectile;
}
void CProjectileComponent::Update(int deltaTime)
{
    if (m_unk_90) {
        m_unk_90 = false;
        deltaTime = 0;
    }
    if (m_componentProjectile->m_unk_4)
        return;

    if (UpdateBullet(deltaTime)) {
        if (m_unk_94) {
            glitch::core::vector3df targetDirection = m_unk_94->GetPosition() - CBullet::m_unk_10;
            targetDirection.normalize();
            CBullet::m_unk_4 = CBullet::m_unk_4 + (targetDirection - CBullet::m_unk_4) * (m_componentProjectile->m_unk_28 * 0.001f * deltaTime);
            CBullet::m_unk_4.normalize();
            CBullet::m_unk_34 = CBullet::m_unk_4 * CBullet::m_unk_40;
        }

        const float growth = m_componentProjectile->m_unk_18 * deltaTime * 0.001f;
        m_unk_84 += glitch::core::vector3df(growth, growth, growth);

        if (!CBullet::m_unk_48) {
            GlobalEventManager::GetInstance()->raiseSync(EvBulletTravel(CBullet::m_unk_1C, CBullet::m_unk_10,
                m_componentProjectile->m_unk_8 * CBullet::m_unk_54, m_unk_78, m_componentProjectile->m_unk_14 * m_unk_84.Z,
                m_unk_74, IComponent::m_gameObject, CBullet::m_unk_50));
        }
        IComponent::m_gameObject->SetPosition(CBullet::m_unk_10);
        IComponent::m_gameObject->SetScale(m_unk_84);
        if (CBullet::m_unk_4C > 0.0f) {
            IComponent::m_gameObject->SetOrientation(CBullet::m_unk_10 - CBullet::m_unk_1C, glitch::core::vector3df(0.0f, 0.0f, 1.0f));
        }
    } else {
        if (!CBullet::m_unk_48) {
            GlobalEventManager::GetInstance()->raiseSync(EvBulletTravel(CBullet::m_unk_1C, CBullet::m_unk_10,
                m_componentProjectile->m_unk_8 * CBullet::m_unk_54, m_unk_78, m_componentProjectile->m_unk_14 * m_unk_84.Z,
                m_unk_74, IComponent::m_gameObject, CBullet::m_unk_50));
        }
        Die();
    }
}

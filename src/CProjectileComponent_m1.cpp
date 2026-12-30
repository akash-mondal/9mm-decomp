#include "game/CProjectileComponent.h"
#include "game/CComponentProjectile.h"
#include "game/CEffectComponent.h"
#include "game/CGameObject.h"
#include "game/C9mmSceneManager.h"
#include "game/CGlobalRootSceneNode.h"
#include "game/CLevel.h"
#include "game/EvBulletTravel.h"
#include "game/GlobalEventManager.h"
#include "game/ILevelPool.h"
#include "game/VoxSoundManager.h"
#include "glitch/scene/ISceneNode.h"
#include <cstdio>

extern int random(int maxVal);
extern C9mmSceneManager *g_sceneManager;

struct ProjectileTargetLike
{
    virtual void pad0();
    virtual void pad1();
    virtual void pad2();
    virtual void pad3();
    virtual glitch::core::vector3df GetPosition();
};

static inline void assertSingleton(const void *singleton, const char *file, int line)
{
    if (!singleton) {
        std::printf("assert %s failed(%d) %s\n", "0 != Singleton", line, file);
    }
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

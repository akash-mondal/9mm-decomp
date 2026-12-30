#include "game/CProjectileComponent.h"
#include "game/CComponentProjectile.h"
#include "game/CEffectComponent.h"
#include "game/CGameObject.h"
#include "game/CLevel.h"
#include "game/EvBulletTravel.h"
#include "game/GlobalEventManager.h"
#include "game/ILevelPool.h"
#include "game/VoxSoundManager.h"
#include "glitch/scene/ISceneNode.h"
#include <cstdio>

extern int random(int maxVal);

struct SceneManagerLike
{
    char pad_0[0x1AC];
    glitch::scene::ISceneNode *m_rootNode;
};
extern SceneManagerLike *g_sceneManager;

struct ProjectileTargetLike
{
    virtual void pad0();
    virtual void pad1();
    virtual void pad2();
    virtual void pad3();
    virtual glitch::core::vector3df GetPosition();
};

void CProjectileComponent::Die()
{
    IComponent::m_gameObject->SetVisible(false);
    IComponent::m_gameObject->ReqInvalidate();

    if (CProjectileComponent::m_gameObject) {
        CProjectileComponent::m_gameObject->ReqInvalidate();
        CProjectileComponent::m_gameObject->GetSceneNode()->remove();
        CProjectileComponent::m_gameObject = 0;
    }

    const char *effectName = *reinterpret_cast<const char *const *>(&m_componentProjectile->m_unk_2C);
    int nameLen = *reinterpret_cast<const int *>(effectName - 12);
    if (!nameLen) {
        return;
    }

    int poolIdx = reinterpret_cast<ILevelPool *>(CLevel::GetLevel())->GetPoolIndexForEffect(effectName);
    CGameObject *effectObj = static_cast<CGameObject *>(
        reinterpret_cast<ILevelPool *>(CLevel::GetLevel())->GetElementById(poolIdx, true, false));
    g_sceneManager->m_rootNode->addChild(effectObj->GetSceneNode());
    effectObj->SetVisible(true);
    effectObj->SetPosition(IComponent::m_gameObject->m_unk_58);

    CEffectComponent *effectComp = static_cast<CEffectComponent *>(effectObj->GetComponent(0x47));
    effectComp->SetVisible(true);
    effectComp->Restart(false);

    int soundCount = static_cast<int>(m_unk_A0.size());
    if (soundCount != 0) {
        int idx = random(soundCount);
        const char *soundName = m_unk_A0[idx];
        CGameObject *owner = IComponent::m_gameObject;
        if (!VoxSoundManager::Singleton) {
            std::printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x3d,
                        "../../src/IO/Audio/VoxSoundManager.h");
        }
        VoxSoundManager::Singleton->Play(soundName, owner->m_unk_58, 0, false);
    }
}

#include "game/CBulletComponent.h"
#include "game/CEffectComponent.h"
#include "game/CGameObject.h"
#include "game/CGlobalRootSceneNode.h"
#include "game/MpManager.h"
#include "functions.h"
#include "globals.h"

void CBulletComponent::TriggerExplosion(CGameObject *gameObject)
{
    CEffectComponent *effectComponent = static_cast<CEffectComponent *>(gameObject->GetComponent(0x47));
    if (effectComponent) {
        CGlobalRootSceneNode *globalRootSceneNode = g_sceneManager->m_globalRootSceneNode;
        globalRootSceneNode->addChild(gameObject->GetSceneNode());
        gameObject->SetPosition(m_unk_10);
        effectComponent->SetVisible(1);
        effectComponent->Restart(0);
    }
    MpManager **mpManager = static_cast<MpManager **>(&MpManager::Singleton);
    if (m_componentBullet->m_unk_2C <= 0) {
        return;
    }
    if (!MpManager::Singleton) {
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x6e, "../../src/MultiplayerManager/MpManager.h");
    }
    MpManager *mpManager2 = *mpManager;
    if (mpManager2->IsMultiplayerGame()) {
        if (!*mpManager) {
            printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x6e, "../../src/MultiplayerManager/MpManager.h");
        }
        mpManager2 = *mpManager;
        if (mpManager2->IsServer()) {
            short number = gameObject->m_unk_7C;
            if (!*mpManager) {
                printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x6e, "../../src/MultiplayerManager/MpManager.h");
            }
            (*mpManager)->MP_ServerAddBulletEffectMessage(number, m_unk_10);
        }
    }
}

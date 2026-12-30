#include "game/CPickableComponent.h"
#include "game/CGameObject.h"
#include "game/CLevel.h"
#include "game/MpManager.h"

void CPickableComponent::Remove()
{
    ShowBillboardIcon(false);

    if (MpManager::Singleton == 0) {
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x6e,
               "../../src/MultiplayerManager/MpManager.h");
    }
    MpManager *manager = MpManager::Singleton;
    if (manager->IsMultiplayerGame()) {
        if (MpManager::Singleton == 0) {
            printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x6e,
                   "../../src/MultiplayerManager/MpManager.h");
        }
        manager = MpManager::Singleton;
        if (manager->IsServer()) {
            CLevel::GetLevel()->RemoveReplicatedObjectFromQueue(m_gameObject->m_unk_54);
        }
    }

    m_gameObject->SetVisible(false);
    m_gameObject->Enable(false);
    m_gameObject->ReqInvalidate();
}

int CPickableComponent::GetType() const
{
    return 0x36;
}

void CPickableComponent::Enable(bool enabled)
{
    m_unk_D = enabled;
}

#include "game/CPickableComponent.h"
#include "game/CComponentPickableItem.h"
#include "game/CGameObject.h"
#include "game/CLevel.h"
#include "game/MpManager.h"
#include "game/FlashManager.h"
#include "game/CGameProgress.h"
#include "game/CLuaScriptManager.h"
#include "Menus/HudState.h"

void CPickableComponent::ForcePickupAsWeapon()
{
    if (m_componentPickableItem->m_unk_4 != 0) {
        if (MpManager::Singleton == 0) {
            printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x6e,
                   "../../src/MultiplayerManager/MpManager.h");
        }
        if (!MpManager::Singleton->IsMultiplayerGame())
            return;
    }

    if (MpManager::Singleton == 0) {
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x6e,
               "../../src/MultiplayerManager/MpManager.h");
    }
    if (!MpManager::Singleton->IsMultiplayerGame()) {
        CLevel::GetLevel()->m_weaponManager->PickUpWeapon(m_componentPickableItem->m_unk_10, true);
        PlayPickUpWeaponSound();
    } else if (CLevel::GetLevel()->m_weaponManager->GetWeaponObjectFromID(
                   m_componentPickableItem->m_unk_10) == 0) {
        CLevel::GetLevel()->m_weaponManager->PickUpWeaponMP(m_componentPickableItem->m_unk_10);
        PlayPickUpWeaponSound();
    }

    if (m_componentPickableItem->m_unk_20 > 0 && m_unk_24 > 0) {
        CLevel::GetLevel()->m_weaponManager->PickupAmmo(m_componentPickableItem->m_unk_C,
                                                       m_componentPickableItem->m_unk_20);
        static_cast<Menus::HudState *>(FlashManager::GetInstance()->GetHud())
            ->PickNotify(m_componentPickableItem->m_unk_14, m_unk_24);
    }

    if (m_unk_18 != -1) {
        if (CLuaScriptManager::Singleton == 0) {
            printf("assert %s failed(%d) %s\n", "0 != Singleton", 0xa3,
                   "../../src/Gameplay/Core/Scripts/LuaScript.h");
        }
        CLuaScriptManager::Singleton->StartFunction(m_unk_18, 0, 0);
    }

    Remove();

    if (CGameProgress::Singleton[0] == 0) {
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x1b,
               "../../src/GameProgress.h");
    }
    CGameProgress::Singleton[0]->m_trophyManager.OnWeaponPickup(m_gameObject->m_unk_7C);
}

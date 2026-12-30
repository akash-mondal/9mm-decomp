#include "game/CWeaponManager.h"
#include "game/CWeaponComponent.h"
#include "game/IComponent.h"
#include "functions.h"
#include "globals.h"
#include "game/CGameObject.h"
#include "game/CLevel.h"
#include "game/FlashManager.h"
#include "Menus/HudState.h"
#include "game/WeaponSwitcher.h"

void CWeaponManager::SetNotLoadedAmmo(int value)
{
    IComponent *component = 0;
    if (m_unk_34) {
        component = m_unk_34->GetComponent(0x1e);
    }
    m_unk_4[*reinterpret_cast<int *>(*reinterpret_cast<int *>(&component[1].m_unk_C) + 0x48) - 1] = value;
}

int CWeaponManager::GetCurrentWeaponFireRate(bool enabled) const
{
    CWeaponComponent *weaponComponent;
    if (m_unk_34) {
        weaponComponent = static_cast<CWeaponComponent *>(m_unk_34->GetComponent(0x1e));
    } else {
        weaponComponent = 0;
    }
    return weaponComponent->GetFireRate(enabled);
}

int CWeaponManager::GetCurrentWeaponType() const
{
    IComponent *component = 0;
    if (m_unk_34) {
        component = m_unk_34->GetComponent(0x1e);
    }
    return *reinterpret_cast<int *>(*reinterpret_cast<int *>(&component[1].m_unk_C) + 4);
}

int CWeaponManager::GetCurrentWeaponID() const
{
    CWeaponComponent *weaponComponent = 0;
    if (m_unk_34) {
        weaponComponent = static_cast<CWeaponComponent *>(m_unk_34->GetComponent(0x1e));
    }
    return weaponComponent->GetWeaponID();
}

void CWeaponManager::RequestSwitchWeaponToType(int value)
{
    CWeaponComponent *weaponComponent = static_cast<CWeaponComponent *>(GetWeaponComponentFromType(value));
    if (weaponComponent) {
        RequestSwitchWeapon(weaponComponent->GetWeaponID());
    }
}

void CWeaponManager::ShowLeftWeapon(bool enabled)
{
    CWeaponComponent *weaponComponent;
    IComponent *component;
    if (m_unk_34) {
        component = m_unk_34->GetComponent(0x1e);
    } else {
        component = 0;
    }
    if (*reinterpret_cast<char *>(*reinterpret_cast<int *>(&component[1].m_unk_C) + 0xc)) {
        if (m_unk_34) {
            weaponComponent = static_cast<CWeaponComponent *>(m_unk_34->GetComponent(0x1e));
        } else {
            weaponComponent = 0;
        }
        weaponComponent->ShowLeftWeapon(enabled);
    }
}

void CWeaponManager::RequestReloadWeapon()
{
    CWeaponComponent *weaponComponent;
    IComponent *component;
    if (m_unk_34) {
        weaponComponent = static_cast<CWeaponComponent *>(m_unk_34->GetComponent(0x1e));
    } else {
        weaponComponent = 0;
    }
    int number = weaponComponent->m_ammo;
    if (number >= weaponComponent->GetClipSize()) {
        return;
    }
    if (GetNotLoadedAmmo()) {
        if (m_unk_34) {
            component = m_unk_34->GetComponent(0x1e);
        } else {
            component = 0;
        }
        if (*reinterpret_cast<int *>(*reinterpret_cast<int *>(&component[1].m_unk_C) + 4) == 5) {
            FlashManager *flashManager = FlashManager::GetInstance();
            static_cast<Menus::HudState *>(flashManager->GetHud())->SniperZoomOut();
        }
        CLevel *level = CLevel::GetLevel();
        level->GetPlayerComponent()->RequestReloadAnimation(1);
        if (!m_unk_218) {
            weaponComponent->PlayReloadSound();
        }
        m_unk_48 = 0;
        m_unk_218 = 1;
        StopShooting(0);
    }
}

void CWeaponManager::RequestSwitchWeapon(int value)
{
    CLevel *level = CLevel::GetLevel();
    if (level->GetPlayerComponent()->m_unk_180 == 4) {
        Menus::HudState *hudState = static_cast<Menus::HudState *>(FlashManager::GetInstance()->GetHud());
        static_cast<WeaponSwitcher *>(hudState->GetWeaponSwitcher())->UpdateInstantly();
        return;
    }
    m_unk_38 = GetWeaponObjectFromID(value);
    IComponent *component = 0;
    if (m_unk_34) {
        component = m_unk_34->GetComponent(0x1e);
    }
    if (*reinterpret_cast<int *>(*reinterpret_cast<int *>(&component[1].m_unk_C) + 4) != 5) {
        return;
    }
    if (!CLevel::GetLevel()) {
        return;
    }
    level = CLevel::GetLevel();
    if (level->GetPlayer() && !CLevel::GetLevel()->m_unk_71) {
        CGameObject *gameObject = CLevel::GetLevel()->GetPlayer();
        gameObject->SetVisible(1);
    }
}

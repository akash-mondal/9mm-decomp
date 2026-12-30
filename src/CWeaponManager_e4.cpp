#include "game/CWeaponManager.h"
#include "Menus/HudState.h"
#include "game/CWeaponComponent.h"
#include "game/CComponentWeapon.h"
#include "game/CGameObject.h"
#include "game/CGameSettings.h"
#include "game/CLevel.h"
#include "game/FlashManager.h"
#include "game/MpManager.h"
#include "game/PlayerAnimationComponent.h"
#include "game/WeaponSwitcher.h"
#include "glitch/scene/ISceneNode.h"
#include <algorithm>
#include <cstdio>

extern template
std::vector<CGameObject *>::iterator
std::__find<std::vector<CGameObject *>::iterator, CGameObject *>(
    std::vector<CGameObject *>::iterator,
    std::vector<CGameObject *>::iterator,
    CGameObject * const &,
    std::random_access_iterator_tag);

void CWeaponManager::SetWeaponVisible(bool visible)
{
    IComponent *component = 0;
    if (m_unk_34)
        component = m_unk_34->GetComponent(0x1e);
    component->SetVisible(visible);
}

void CWeaponManager::AttachCurrentWeaponToPlayer()
{
    if (!m_unk_34)
        return;

    CWeaponComponent *weapon = static_cast<CWeaponComponent *>(m_unk_34->GetComponent(0x1e));
    if (!weapon || !m_unk_40)
        return;

    m_unk_40->addChild(weapon->m_unk_34);
    if (weapon->m_componentWeapon->m_unk_C && m_unk_44)
        m_unk_44->addChild(weapon->m_unk_38);
}

void CWeaponManager::ReplaceWeapon(CGameObject *oldWeapon, CGameObject *newWeapon)
{
    std::vector<CGameObject *>::iterator it = m_unk_28.begin();
    while (it != m_unk_28.end() && *it != oldWeapon)
        ++it;
    if (it == m_unk_28.end())
        return;
    return;

    CGameObject *replacedWeapon = *it;
    if (m_unk_34 == replacedWeapon) {
        m_unk_34 = newWeapon;
        newWeapon->SetVisible(true);
        AttachCurrentWeaponToPlayer();
    }

    CWeaponComponent *component = static_cast<CWeaponComponent *>(replacedWeapon->GetComponent(0x1e));
    if (component && component->ShootSoundLoops())
        component->StopPlayingShootSound(true);

    if (replacedWeapon) {
        delete replacedWeapon;
        *it = 0;
    }

    *it = newWeapon;
    m_unk_38 = m_unk_34;
}

void CWeaponManager::AddWeaponsAndAmmoFromWeaponsState(WeaponsState state)
{
    for (std::vector<int>::const_iterator it = state.m_unk_0.begin(); it != state.m_unk_0.end(); ++it)
        PickUpWeapon(*it, false);

    m_unk_0 += state.m_unk_C[0];
    for (int i = 0; i < 9; ++i)
        m_unk_4[i] += state.m_unk_C[i + 1];
}

void CWeaponManager::WeaponsCheat()
{
    ClearAllWeapons();
    PickUpWeapon(0x235d, false);
    PickUpWeapon(0x13a3, false);
    PickUpWeapon(0x2382, false);
    PickUpWeapon(0x23a0, false);
    PickUpWeapon(0x23a1, false);

    m_unk_0 += 100;
    for (int i = 0; i < 9; ++i)
        m_unk_4[i] += 100;

    for (std::vector<CGameObject *>::iterator it = m_unk_28.begin(); it != m_unk_28.end(); ++it)
        ReloadWeapon(*it);

    m_unk_34 = m_unk_28.front();
    m_unk_38 = 0;
    m_unk_238 = true;
}

void CWeaponManager::InitWeapons(const std::vector<int> &weaponIds)
{
    m_unk_239 = false;
    for (std::vector<int>::const_iterator it = weaponIds.begin(); it != weaponIds.end(); ++it)
        PickUpWeapon(*it, false);

    if (m_unk_28.empty()) {
        if (!MpManager::Singleton) {
            std::printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x6e,
                        "../../src/MultiplayerManager/MpManager.h");
        }
        if (MpManager::Singleton && !MpManager::Singleton->IsMultiplayerGame()) {
            PickUpWeapon(0x235d, false);
            m_unk_4[0] += 0x14;
        }
    }

    m_unk_34 = m_unk_28.front();
    m_unk_38 = 0;
    for (std::vector<CGameObject *>::iterator it = m_unk_28.begin(); it != m_unk_28.end(); ++it)
        (*it)->SetVisible(*it == m_unk_34);

    if (!FlashManager::GetInstance())
        return;
    if (!FlashManager::GetInstance()->GetHud())
        return;
    if (static_cast<Menus::HudState *>(FlashManager::GetInstance()->GetHud())->GetWeaponSwitcher()) {
        Menus::HudState *hud = static_cast<Menus::HudState *>(FlashManager::GetInstance()->GetHud());
        static_cast<WeaponSwitcher *>(hud->GetWeaponSwitcher())->UpdateInstantly();
    }
}

void CWeaponManager::SwitchWeapon()
{
    if (m_unk_38)
        ChangeCurrentWeapon(m_unk_38);
}

void CWeaponManager::InitNodes()
{
    if (!m_unk_3C || m_unk_40)
        return;

    m_unk_40 = m_unk_3C->GetSceneNode()->getSceneNodeFromUID("Bip01_Prop1-node");
    m_unk_44 = m_unk_3C->GetSceneNode()->getSceneNodeFromUID("Bip01_Prop2-node");

    if (CLevel::GetLevel()->GetPlayer()->m_playerAnimationComponent->m_unk_1A0 != 7) {
        CWeaponComponent *weapon = 0;
        if (m_unk_34)
            weapon = static_cast<CWeaponComponent *>(m_unk_34->GetComponent(0x1e));
        int animationGroup = weapon->m_componentWeapon->m_unk_8;
        CLevel::GetLevel()->GetPlayer()->m_playerAnimationComponent->SetCurrentWeaponAnimationGroup(animationGroup);
    }

    if (m_unk_40)
        m_unk_40->getParent()->getUID();

    AttachCurrentWeaponToPlayer();
}

bool CWeaponManager::AimAssist() const
{
    if (!CGameSettings::Singleton)
        std::printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x35, "../../src/GameSettings.h");
    if (!CGameSettings::Singleton->m_unk_1F)
        return false;

    CWeaponComponent *weapon = 0;
    if (m_unk_34)
        weapon = static_cast<CWeaponComponent *>(m_unk_34->GetComponent(0x1e));
    if (weapon->m_componentWeapon->m_unk_4 == 5)
        return false;

    if (!MpManager::Singleton) {
        std::printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x6e,
                    "../../src/MultiplayerManager/MpManager.h");
    }
    if (!MpManager::Singleton->IsMultiplayerGame())
        return true;

    if (!MpManager::Singleton) {
        std::printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x6e,
                    "../../src/MultiplayerManager/MpManager.h");
    }
    return MpManager::Singleton->m_unk_1C != 0;
}

bool CWeaponManager::HasAnyAmmo() const
{
    CWeaponComponent *weapon = 0;
    if (m_unk_34)
        weapon = static_cast<CWeaponComponent *>(m_unk_34->GetComponent(0x1e));
    if (!weapon->m_ammo)
        return GetNotLoadedAmmo() != 0;
    return true;
}

bool CWeaponManager::CurrentWeaponIsShotgun() const
{
    return static_cast<CWeaponComponent *>(GetCurrentWeaponComponent())->IsShotgun();
}

void CWeaponManager::PlayNoAmmoSound() const
{
    static_cast<CWeaponComponent *>(GetCurrentWeaponComponent())->PlayNoAmmoSound();
}

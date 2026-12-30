#include "game/CWeaponManager.h"
#include "Menus/HudState.h"
#include "game/CComponentLevelProperties.h"
#include "game/CComponentWeapon.h"
#include "game/CContainerAmmo.h"
#include "game/CContainerBulletCategory.h"
#include "game/CContainerWeapon.h"
#include "game/CGameObject.h"
#include "game/CGameObjectManager.h"
#include "game/CGameProgress.h"
#include "game/CLevel.h"
#include "game/CPickableComponent.h"
#include "game/CUpgradesManager.h"
#include "game/CWeaponComponent.h"
#include "game/FlashManager.h"
#include "game/MpManager.h"
#include "game/WeaponSwitcher.h"
#include <cstdio>
#include <vector>

extern int g_ScreenW;
extern int g_ScreenH;
int random(int minValue, int maxValue);

enum
{
    COMPONENT_WEAPON = 0x1e,
    COMPONENT_PICKABLE = 0x36,
    WEAPON_TYPE_COUNT = 7,
    UPGRADE_EXTRA_WEAPON = 0x1e,
    EXTRA_WEAPON_ID = 0x23a1
};

static inline CWeaponComponent *getWeaponComponent(CGameObject *weapon)
{
    return static_cast<CWeaponComponent *>(weapon->GetComponent(COMPONENT_WEAPON));
}

static inline Menus::HudState *getHud()
{
    return static_cast<Menus::HudState *>(FlashManager::GetInstance()->GetHud());
}

static void updateWeaponSwitcher()
{
    if (FlashManager::GetInstance() && getHud() && getHud()->GetWeaponSwitcher())
        static_cast<WeaponSwitcher *>(getHud()->GetWeaponSwitcher())->UpdateInstantly();
}

glitch::core::stringc CWeaponManager::GetWeaponFlashIconFromID(int weaponId)
{
    for (int type = 0; type < WEAPON_TYPE_COUNT; ++type)
    {
        CWeaponComponent *weapon = static_cast<CWeaponComponent *>(GetWeaponComponentFromType(type));
        if (weapon)
            if (weapon->GetWeaponID() == weaponId)
                return weapon->m_componentWeapon->m_unk_68;
    }
    return "";
}

void CWeaponManager::PickUpWeapon(int weaponId, bool dropCurrent)
{
    if (GetWeaponObjectFromID(weaponId))
        return;

    CGameObject *newWeapon = NULL;
    newWeapon = CLevel::GetLevel()->m_gameObjectManager->CreateObjectFromLibrary(weaponId, NULL, NULL);
    if (!newWeapon)
        return;

    CWeaponComponent *newComponent = getWeaponComponent(newWeapon);
    newComponent->Init();
    ReloadWeapon(newWeapon);

    CGameObject *currentWeapon = GetWeaponObjectFromType(newComponent->m_componentWeapon->m_unk_4);
    if (currentWeapon)
    {
        CWeaponComponent *currentComponent = getWeaponComponent(currentWeapon);
        if (dropCurrent)
        {
            const int pickupId = currentComponent->m_componentWeapon->m_unk_60;
            CGameObject *pickup = CLevel::GetLevel()->GetElementById(pickupId, true, true);
            if (!pickup)
                return;
            pickup->Init(NULL);
            static_cast<CPickableComponent *>(pickup->GetComponent(COMPONENT_PICKABLE))->m_unk_24 = 0;
            pickup->SetPosition(CLevel::GetLevel()->GetPlayer()->m_unk_58);
            pickup->SetRotation(glitch::core::vector3df(0.0f, 0.0f, static_cast<float>(random(0, 360))));
        }
        RestoreLoadedAmmo(currentComponent);
        ReplaceWeapon(currentWeapon, newWeapon);
    }
    else if (m_unk_28.empty() ||
             getWeaponComponent(m_unk_28.back())->m_componentWeapon->m_unk_4 < newComponent->m_componentWeapon->m_unk_4)
    {
        m_unk_28.push_back(newWeapon);
    }
    else
    {
        // the weapons are sorted by their type
        for (std::vector<CGameObject *>::iterator position = m_unk_28.begin(); position != m_unk_28.end(); ++position)
        {
            if (getWeaponComponent(*position)->m_componentWeapon->m_unk_4 > newComponent->m_componentWeapon->m_unk_4)
            {
                m_unk_28.insert(position, newWeapon);
                break;
            }
        }
    }
    if (FlashManager::GetInstance() && static_cast<Menus::HudState *>(FlashManager::GetInstance()->GetHud()) && static_cast<Menus::HudState *>(FlashManager::GetInstance()->GetHud())->GetWeaponSwitcher())
        static_cast<WeaponSwitcher *>(static_cast<Menus::HudState *>(FlashManager::GetInstance()->GetHud())->GetWeaponSwitcher())->UpdateInstantly();
}

void CWeaponManager::OnLevelStart()
{
    m_unk_239 = false;
    ClearAllWeapons();
    memset(&m_unk_0, 0, 10 * sizeof(int));

    static_cast<WeaponSwitcher *>(static_cast<Menus::HudState *>(FlashManager::GetInstance()->GetHud())->GetWeaponSwitcher())->Init(this);

    if (!MpManager::GetInstance()->IsMultiplayerGame())
    {
        std::vector<int> weaponIds;
        for (std::vector<CContainerWeapon>::iterator weapon = CLevel::GetLevel()->m_componentLevelProperties->m_unk_38.begin();
             weapon != CLevel::GetLevel()->m_componentLevelProperties->m_unk_38.end(); ++weapon)
            weaponIds.push_back(weapon->m_unk_0);

        if (CGameProgress::GetInstance()->m_upgradesManager.IsItemUnlocked(UPGRADE_EXTRA_WEAPON, 0))
            weaponIds.push_back(EXTRA_WEAPON_ID);
        InitWeapons(weaponIds);

        std::vector<std::pair<int, int> > ammo;
        for (unsigned int i = 0; i != CLevel::GetLevel()->m_componentLevelProperties->m_unk_44[0].m_unk_0.size(); ++i)
        {
            const int count = CLevel::GetLevel()->m_componentLevelProperties->m_unk_44[0].m_unk_0[i].m_unk_4;
            const int category = CLevel::GetLevel()->m_componentLevelProperties->m_unk_44[0].m_unk_0[i].m_unk_0;
            std::pair<int, int> entry;
            entry.second = count;
            entry.first = category;
            ammo.push_back(entry);
        }
        InitAmmo(ammo);

        if (FlashManager::GetInstance() && static_cast<Menus::HudState *>(FlashManager::GetInstance()->GetHud()) && static_cast<Menus::HudState *>(FlashManager::GetInstance()->GetHud())->GetWeaponSwitcher())
            static_cast<WeaponSwitcher *>(static_cast<Menus::HudState *>(FlashManager::GetInstance()->GetHud())->GetWeaponSwitcher())->UpdateInstantly();
    }

    m_unk_21C = 0;
    m_unk_220 = 1.0f;
    m_unk_1E4.m_value = glitch::core::vector2df(static_cast<float>(g_ScreenW / 2), static_cast<float>(g_ScreenH / 2));
    m_unk_1E4.m_samples.clear();
    m_unk_239 = false;
}

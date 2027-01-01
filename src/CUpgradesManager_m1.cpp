#include "game/CUpgradesManager.h"
#include "game/CArmorManager.h"
#include "game/CBulletsManager.h"
#include "game/CComponentWeapon.h"
#include "game/CGameProgress.h"
#include "game/CLevel.h"
#include "game/COnline.h"
#include "game/CWeaponComponent.h"
#include "game/CWeaponManager.h"
#include "game/MpManager.h"
#include "game/MpProfile.h"
#include "game/SLevelUpAwards.h"
#include "game/TrackingLog.h"
#include "game/XPlayerLeaderBoard.h"
#include "game/XPlayerManager.h"
#include <cmath>

extern int ITEM_COST[] __asm("__ZN12_GLOBAL__N_1L9ITEM_COSTE") __attribute__((visibility("hidden")));
extern int LEVEL_UP_ITEMS_ONLINE[] __asm("__ZN12_GLOBAL__N_1L21LEVEL_UP_ITEMS_ONLINEE") __attribute__((visibility("hidden")));
extern int LEVEL_UP_AMOUNTS_ONLINE[] __asm("__ZN12_GLOBAL__N_1L23LEVEL_UP_AMOUNTS_ONLINEE") __attribute__((visibility("hidden")));
extern SLevelUpAwards LEVEL_UP_AWARDS_ONLINE[] __asm("__ZN12_GLOBAL__N_122LEVEL_UP_AWARDS_ONLINEE") __attribute__((visibility("hidden")));
extern int MONEY_PACK_PRICES[5][2] __asm("__ZN12_GLOBAL__N_1L17MONEY_PACK_PRICESE") __attribute__((visibility("hidden")));

static const char* const kUpgradesManagerFile =
    "/Developer/Gameloft/9mm/trunk/prj/MacOsx/../../src/Game/Progress/UpgradesManager.cpp";
static const char* const kItemRangeAssert = "eItemID >= 0 && eItemID < E_ITEM_ID_COUNT";

static inline MpManager* GetMpManager()
{
    if (!MpManager::Singleton) {
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 110, "../../src/MultiplayerManager/MpManager.h");
    }
    return MpManager::Singleton;
}

static inline MpProfile* GetMpProfile()
{
    if (!MpProfile::Singleton) {
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 17, "../../src/MultiplayerManager/MpProfile.h");
    }
    return MpProfile::Singleton;
}

static inline XPlayerManager* GetXPlayerManager()
{
    if (!XPlayerManager::Singleton) {
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 201,
            "../../src/IO/Network/XPlayerManager/XPlayerManager.h");
    }
    return XPlayerManager::Singleton;
}

static inline TrackingLog* GetTrackingLog()
{
    if (!TrackingLog::Singleton[0]) {
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 67,
            "/Developer/Gameloft/9mm/trunk/prj/MacOsx/../../src/Game/Progress/TrackingLog.h");
    }
    return TrackingLog::Singleton[0];
}

static inline CGameProgress* GetGameProgress()
{
    if (!CGameProgress::Singleton[0]) {
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 27, "../../src/GameProgress.h");
    }
    return CGameProgress::Singleton[0];
}

static inline bool IsPurchasedItem(const CUpgradesManager* mgr, int itemID)
{
    if (static_cast<unsigned int>(itemID) > 0x44) {
        printf("assert %s failed(%d) %s\n", kItemRangeAssert, 0x644, kUpgradesManagerFile);
    }
    if (itemID < 0x18) {
        return false;
    }
    return mgr->m_unk_10[itemID - 0x18] != 0;
}

int CUpgradesManager::GetFakeMoneyGainFromRealMoneyPack(int pack) const
{
    return MONEY_PACK_PRICES[pack][1];
}

bool CUpgradesManager::CanAffordItem(int itemID) const
{
    const int *costs = reinterpret_cast<const int *>(0x55ac80);
    return m_unk_0 >= costs[itemID];
}

int CUpgradesManager::GetItemCost(int itemID) const
{
    return ITEM_COST[itemID];
}

SLevelUpAwards CUpgradesManager::GetAwardsForLevel(int level, bool) const
{
    int index = level - 1;
    SLevelUpAwards awards = LEVEL_UP_AWARDS_ONLINE[index];
    awards.m_unk_8 = LEVEL_UP_ITEMS_ONLINE[index];
    awards.m_unk_C = LEVEL_UP_AMOUNTS_ONLINE[index];
    return awards;
}

bool CUpgradesManager::BuyItem(int itemID)
{
    if (static_cast<unsigned int>(itemID) > 0x44) {
        printf("assert %s failed(%d) %s\n", kItemRangeAssert, 0x458, kUpgradesManagerFile);
    }

    const int cost = ITEM_COST[itemID];
    if (!(IsItemAvailableForPurchase(itemID) && m_unk_0 >= ITEM_COST[itemID])) {
        return false;
    }

    if (static_cast<unsigned int>(itemID) <= 5) {
        const int armorIndex = itemID / 2;
        const int armorAmount = (itemID & 1) ? 50 : 10;
        BuyArmor(armorIndex, armorAmount);
    } else if (static_cast<unsigned int>(itemID - 6) <= 9) {
        int bulletCount = (itemID & 1) ? 300 : 100;
        if (itemID == 14) {
            bulletCount = 15;
        } else if (itemID == 15) {
            bulletCount = 45;
        }
        BuyWeaponBullets(itemID, bulletCount);
    } else if (static_cast<unsigned int>(itemID - 16) <= 7) {
        const int explosiveCategory = itemID - 16;
        const int explosiveCount = (explosiveCategory & 1) ? 150 : 50;
        BuyExplosiveBullets(explosiveCategory / 2, explosiveCount);
    } else if (static_cast<unsigned int>(itemID - 24) <= 44) {
        if (IsItemLockedForPurchase(itemID)) {
            return false;
        }
        m_unk_10[itemID - 24] = 1;
    }

    const int trackingIndex = itemID - 24;
    if (static_cast<unsigned int>(trackingIndex) <= 0x1d) {
        GetTrackingLog()->AddEntry(0x7a6, -1, -1, -1, -1, -1, -1, -1, -1, itemID, -1, -cost, -1);
    } else if (static_cast<unsigned int>(itemID) <= 5 ||
               static_cast<unsigned int>(trackingIndex) <= 0x2c) {
        GetTrackingLog()->AddEntry(0x7a7, -1, -1, -1, -1, -1, -1, -1, -1, -1, itemID, -cost, -1);
    } else {
        GetTrackingLog()->AddEntry(0x7a2, -1, -1, -1, -1, -1, -1, itemID, -1, -1, -1, -cost, -1);
    }

    m_unk_0 -= cost;
    GetGameProgress()->Save();
    return true;
}

bool CUpgradesManager::IsItemLockedForPurchase(int itemID) const
{
    if (static_cast<unsigned int>(itemID) > 0x44) {
        printf("assert %s failed(%d) %s\n", kItemRangeAssert, 0x411, kUpgradesManagerFile);
    }

    int itemOffset = itemID - 0x36;
    if (static_cast<unsigned int>(itemOffset) > 0xe || itemOffset % 3 == 0) {
        return false;
    }

    int profileXp = GetMpProfile()->m_unk_20;
    int level = GetMpManager()->MP_GetPlayerLevel(profileXp);
    if (GetMpManager()->IsOnline()) {
        XPlayerLeaderBoard* leaderboard =
            static_cast<XPlayerLeaderBoard*>(GetXPlayerManager()->m_online->m_unk_4);
        int onlineXp = leaderboard->getCurrentPlayerLeaderboardXP();
        level = GetMpManager()->MP_GetPlayerLevel(onlineXp);
    }

    int unlockedItem = itemID - 1;
    if (static_cast<unsigned int>(unlockedItem) > 0x44) {
        printf("assert %s failed(%d) %s\n", kItemRangeAssert, 0x644, kUpgradesManagerFile);
    }

    return !(unlockedItem > 0x17 && m_unk_10[unlockedItem - 0x18] != 0) && !IsItemUnlocked(unlockedItem, level);
}

bool CUpgradesManager::IsItemUnlocked(int itemID, int level) const
{
    if (static_cast<unsigned int>(itemID) < 6) {
        return m_armorManager->GetArmorCount(itemID / 2) > 0;
    }

    if (level <= 0) {
        if (GetMpManager()->m_unk_0 == 0) {
            int xp = GetMpProfile()->m_unk_20;
            level = GetMpManager()->MP_GetPlayerLevel(xp);
        } else {
            MpManager* mp = GetMpManager();
            int xp = mp->m_unk_4510[mp->m_unk_4]->m_unk_34;
            level = mp->MP_GetPlayerLevel(xp);
        }
    }

    if (IsPurchasedItem(this, itemID)) {
        return true;
    }

    return IsUnlockAvailable(itemID, level, true);
}

bool CUpgradesManager::IsItemAvailableForPurchase(int itemID) const
{
    int onlineLevel = 1;
    if (GetMpManager()->IsOnline()) {
        XPlayerLeaderBoard* leaderboard =
            static_cast<XPlayerLeaderBoard*>(GetXPlayerManager()->m_online->m_unk_4);
        int onlineXp = leaderboard->getCurrentPlayerLeaderboardXP();
        onlineLevel = GetMpManager()->MP_GetPlayerLevel(onlineXp);
    }

    int profileXp = GetMpProfile()->m_unk_20;
    int profileLevel = GetMpManager()->MP_GetPlayerLevel(profileXp);

    if (static_cast<unsigned int>(itemID) > 0x44) {
        printf("assert %s failed(%d) %s\n", kItemRangeAssert, 0x644, kUpgradesManagerFile);
    }

    return !(itemID > 0x17 && m_unk_10[itemID - 0x18] != 0)
        && !IsUnlockAvailable(itemID, profileLevel > onlineLevel ? onlineLevel : profileLevel, true);
}

void CUpgradesManager::GiveAwardsAndUnlocks(const SLevelUpAwards& awards)
{
    if (awards.m_unk_8 >= 0 && awards.m_unk_C > 0) {
        AwardItem(awards.m_unk_8, awards.m_unk_C);
    }

    if (awards.m_unk_0 >= 0) {
        GetTrackingLog()->AddEntry(0x7a4, -1, -1, -1, -1, -1, -1, -1, -1, awards.m_unk_0, -1, -1, -1);
    }

    if (awards.m_unk_4 >= 0) {
        GetTrackingLog()->AddEntry(0x7a5, -1, -1, -1, -1, -1, -1, -1, -1, -1, awards.m_unk_4, -1, -1);
    }
}

void CUpgradesManager::BuyWeaponBullets(int bulletCategory, int count)
{
    int weaponCategory;
    switch (bulletCategory) {
    case 6:
    case 7:
        weaponCategory = 2;
        break;
    case 8:
    case 9:
        weaponCategory = 4;
        break;
    case 10:
    case 11:
        weaponCategory = 6;
        break;
    case 12:
    case 13:
        weaponCategory = 9;
        break;
    case 14:
    case 15:
        weaponCategory = 8;
        break;
    default:
        printf("assert %s failed(%d) %s\n",
            "eBulletCategory >= E_ITEM_ID_BULLET_FIRST && eBulletCategory < E_ITEM_ID_BULLET_COUNT + E_ITEM_ID_BULLET_FIRST",
            0x5c9, kUpgradesManagerFile);
        printf("assert %s failed(%d) %s\n",
            "false && \"eBulletCategory does not correspond to a bullet category\"",
            0x5ca, kUpgradesManagerFile);
        return;
    }

    CWeaponManager* weaponManager = CLevel::GetLevel()->m_weaponManager;
    if (CBulletsManager::WeaponIdToCategory(weaponManager->GetCurrentWeaponID()) == weaponCategory) {
        CWeaponComponent* curWeapon = static_cast<CWeaponComponent*>(weaponManager->GetCurrentWeaponComponent());
        int premiumAmmo = curWeapon->GetPremiumAmmo();
        int missing = static_cast<CWeaponComponent*>(weaponManager->GetCurrentWeaponComponent())->m_ammo - premiumAmmo;
        static_cast<CWeaponComponent*>(weaponManager->GetCurrentWeaponComponent())->SetPremiumAmmo(missing + premiumAmmo);
        int weaponType = static_cast<CWeaponComponent*>(weaponManager->GetCurrentWeaponComponent())->m_componentWeapon->m_unk_48;
        int notLoaded = weaponManager->GetNotLoadedAmmo(weaponType);
        weaponManager->SetNotLoadedAmmo(weaponType, missing + notLoaded);
        count -= missing;
    }

    int existing = m_bulletsManager->GetPremiumAmmoCount(weaponCategory);
    m_bulletsManager->SetRegularBullets(weaponCategory, existing + count);
}

void CUpgradesManager::GiveRewardLevelUp(int level)
{
    int reward = level;
    if (level > 15) {
        if (level <= 30) {
            reward = static_cast<int>(ceilf(static_cast<float>(level) * (1.0f / 3.0f))) + 9;
        } else if (level <= 45) {
            reward = static_cast<int>(ceilf(static_cast<float>(level) * (1.0f / 4.0f))) + 11;
        } else if (level <= 72) {
            reward = static_cast<int>(ceilf(static_cast<float>(level) * (1.0f / 5.0f))) + 14;
        } else {
            return;
        }
    }
    if (reward > 0) {
        GetGameProgress()->m_trophyManager.OnMoneyReceived(reward);
        m_unk_0 += reward;
    }
}

void CUpgradesManager::BuyExplosiveBullets(int category, int count)
{
    CWeaponManager *weaponManager = CLevel::GetLevel()->m_weaponManager;
    if (m_bulletsManager->GetExplosiveBulletCountInternal(category) <= 0) {
        for (int i = 0; i < weaponManager->GetWeaponCount(); ++i) {
            CWeaponComponent *weapon = static_cast<CWeaponComponent *>(weaponManager->GetWeaponComponent(i));
            int weaponId = weapon->m_componentWeapon->m_unk_48;
            bool matches = false;
            switch (category) {
            case 0:
                matches = (weaponId == 1 || weaponId == 2);
                break;
            case 2:
                matches = (weaponId >= 3 && weaponId <= 6);
                break;
            case 1:
                matches = (weaponId == 7);
                break;
            case 3:
                matches = (weaponId == 9);
                break;
            }
            if (matches) {
                int loaded = weaponManager->GetLoadedAmmo();
                int notLoaded = weaponManager->GetNotLoadedAmmo(weaponId);
                weaponManager->SetNotLoadedAmmo(weaponId, loaded + notLoaded);
                if (weapon->m_ammo > count) {
                    weapon->SetAmmo(count);
                }
            }
        }
    }
    int existing = m_bulletsManager->GetExplosiveBulletCountInternal(category);
    m_bulletsManager->SetExplosiveBulletCount(category, existing + count);
}

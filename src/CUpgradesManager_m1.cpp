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

extern const int g_0055ac80[];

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

bool CUpgradesManager::IsItemUnlocked(int itemID, int level) const
{
    if (static_cast<unsigned int>(itemID) < 6) {
        return m_armorManager->GetArmorCount(itemID / 2) > 0;
    }

    if (level <= 0) {
        MpManager* mp = GetMpManager();
        int xp;
        if (mp->m_unk_0 == 0) {
            xp = GetMpProfile()->m_unk_20;
            mp = GetMpManager();
        } else {
            int* players = reinterpret_cast<int*>(mp->m_unk_4510);
            int playerPtr = players[mp->m_unk_4];
            xp = *reinterpret_cast<int*>(playerPtr + 0x34);
        }
        level = mp->MP_GetPlayerLevel(xp);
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

    if (itemID > 0x17 && m_unk_10[itemID - 0x18] != 0) {
        return false;
    }

    int level = profileLevel;
    if (profileLevel > onlineLevel) {
        level = onlineLevel;
    }
    return !IsUnlockAvailable(itemID, level, true);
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

    if (unlockedItem > 0x17 && m_unk_10[unlockedItem - 0x18] != 0) {
        return false;
    }
    return !IsItemUnlocked(unlockedItem, level);
}

bool CUpgradesManager::BuyItem(int itemID)
{
    if (static_cast<unsigned int>(itemID) > 0x44) {
        printf("assert %s failed(%d) %s\n", kItemRangeAssert, 0x458, kUpgradesManagerFile);
    }

    const int cost = g_0055ac80[itemID];
    if (!IsItemAvailableForPurchase(itemID)) {
        return false;
    }
    if (m_unk_0 < g_0055ac80[itemID]) {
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
    TrackingLog* log = GetTrackingLog();
    if (static_cast<unsigned int>(trackingIndex) <= 0x1d) {
        log->AddEntry(0x7a6, -1, -1, -1, -1, -1, -1, -1, -1, itemID, -1, -cost, -1);
    } else if (static_cast<unsigned int>(itemID) <= 5 ||
               static_cast<unsigned int>(trackingIndex) <= 0x2c) {
        log->AddEntry(0x7a7, -1, -1, -1, -1, -1, -1, -1, -1, -1, itemID, -cost, -1);
    } else {
        log->AddEntry(0x7a2, -1, -1, -1, -1, -1, -1, itemID, -1, -1, -1, -cost, -1);
    }

    m_unk_0 -= cost;
    GetGameProgress()->Save();
    return true;
}

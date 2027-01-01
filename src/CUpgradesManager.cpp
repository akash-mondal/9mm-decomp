// Only this header was included from the directory of the source file, and so has the absolute path.
#define SOURCE_ROOT "/Developer/Gameloft/9mm/trunk/prj/MacOsx/"
#include "game/TrackingLog.h"
#undef SOURCE_ROOT
#define SOURCE_ROOT ""
#include "game/CUpgradesManager.h"
#include "game/Application.h"
#include "game/CArmorManager.h"
#include "game/CBulletsManager.h"
#include "game/CComponentWeapon.h"
#include "game/CGameProgress.h"
#include "game/CGameSettings.h"
#include "game/CLevel.h"
#include "game/CMemoryStream.h"
#include "game/COnline.h"
#include "game/CStrings.h"
#include "game/CWeaponComponent.h"
#include "game/CWeaponManager.h"
#include "game/MpManager.h"
#include "game/MpProfile.h"
#include "game/SLevelUpAwards.h"
#include "game/StoreKitConnector.h"
#include "game/XPlayerLeaderBoard.h"
#include "game/XPlayerManager.h"
#include <cmath>

void GXCharToChar(char*, const char*, bool);

namespace Menus {
void ShowTransactionFailedMessage(int);
void ShowTransactionSuccessfulMessage();
}

namespace {

void CalculateMonies();
void CalculateCosts();

// The level at which each unlock (item 24 and up) becomes available.
const int LEVEL_REQUIREMENTS_ONLINE[45] = {
    99, 99, 99, 99, 99, 99, 70, 1, 17, 7, 33, 13, 39, 21, 48,
    59, 25, 42, 15, 45, 11, 36, 3, 19, 5, 23, 1, 9, 30, 27,
    12, 24, 35, 14, 20, 38, 22, 32, 41, 7, 18, 29, 5, 16, 26,
};

const int LEVEL_UP_ITEMS_ONLINE[72] = {
    -1, 0, -1, 0, -1, 0, -1, 0, -1, 0, -1, -1, 0, -1, 0,
    -1, 0, -1, -1, 0, -1, 0, -1, 0, -1, -1, 0, 2, -1, 16,
    2, -1, 2, 16, -1, 18, 2, -1, 16, 18, -1, 18, 20, 2, 16,
    18, 20, 0, 18, 20, 2, 16, 18, 20, 0, 18, 20, 2, 16, 18,
    20, 0, 18, 20, 2, 16, 18, 20, 0, 16, 18, 20,
};

const int LEVEL_UP_AMOUNTS_ONLINE[72] = {
    0, 2, 0, 2, 0, 2, 0, 4, 0, 2, 0, 0, 2, 0, 4,
    0, 2, 0, 0, 2, 0, 4, 0, 2, 0, 0, 2, 4, 0, 12,
    2, 0, 2, 12, 0, 20, 4, 0, 12, 20, 0, 20, 20, 4, 12,
    20, 20, 6, 20, 20, 4, 12, 20, 20, 6, 20, 20, 4, 12, 20,
    20, 6, 20, 20, 4, 12, 20, 20, 6, 12, 20, 20,
};

const int LEVEL_REQUIREMENTS_LOCAL[45] = {
    99, 99, 99, 99, 99, 99, 99, 1, 5, 17, 45, 25, 27, 30, 33,
    99, 13, 42, 23, 48, 11, 36, 7, 3, 15, 39, 1, 19, 9, 21,
    10, 22, 33, 12, 18, 36, 20, 30, 39, 5, 16, 27, 3, 14, 24,
};

// Real price in cents, game money (read from the texts at start).
static int MONEY_PACK_PRICES[5][2] = { { 99 }, { 199 }, { 499 }, { 1499 }, { 4999 } };

SLevelUpAwards LEVEL_UP_AWARDS_ONLINE[72];
SLevelUpAwards LEVEL_UP_AWARDS_LOCAL[72];
static int ITEM_COST[69];

}

static const char* const kUpgradesManagerFile =
    "/Developer/Gameloft/9mm/trunk/prj/MacOsx/../../src/Game/Progress/UpgradesManager.cpp";
static const char* const kItemRangeAssert = "eItemID >= 0 && eItemID < E_ITEM_ID_COUNT";

static inline unsigned char IsPurchasedItem(const CUpgradesManager* mgr, int itemID)
{
    if (itemID < 0 || itemID >= 69) {
        printf("assert %s failed(%d) %s\n", kItemRangeAssert, 0x644, kUpgradesManagerFile);
    }
    if (itemID < 0x18) {
        return false;
    }
    return mgr->m_unk_10[itemID - 0x18];
}

bool CUpgradesManager::BuyItem(int itemID)
{
    if (itemID < 0 || itemID >= 69) {
        printf("assert %s failed(%d) %s\n", kItemRangeAssert, 0x458, kUpgradesManagerFile);
    }

    const int cost = ITEM_COST[itemID];
    if (!(IsItemAvailableForPurchase(itemID) && m_unk_0 >= ITEM_COST[itemID])) {
        return false;
    }

    if (itemID >= 0 && itemID <= 5) {
        const int armorIndex = itemID / 2;
        const int armorAmount = (itemID & 1) ? 50 : 10;
        BuyArmor(armorIndex, armorAmount);
    } else if (itemID >= 6 && itemID <= 15) {
        int bulletCount = ((itemID - 6) & 1) ? 300 : 100;
        if (itemID == 14) {
            bulletCount = 15;
        } else if (itemID == 15) {
            bulletCount = 45;
        }
        BuyWeaponBullets(itemID, bulletCount);
    } else if (itemID >= 16 && itemID <= 23) {
        const int explosiveCategory = itemID - 16;
        const int explosiveCount = (explosiveCategory & 1) ? 150 : 50;
        BuyExplosiveBullets(explosiveCategory / 2, explosiveCount);
    } else if (itemID >= 24 && itemID <= 68) {
        if (IsItemLockedForPurchase(itemID)) {
            return false;
        }
        m_unk_10[itemID - 24] = 1;
    }

    if (itemID >= 24 && itemID <= 53) {
        TrackingLog::GetInstance()->AddEntry(0x7a6, -1, -1, -1, -1, -1, -1, -1, -1, itemID, -1, -cost, -1);
    } else if ((itemID >= 0 && itemID <= 5) || (itemID >= 24 && itemID <= 68)) {
        TrackingLog::GetInstance()->AddEntry(0x7a7, -1, -1, -1, -1, -1, -1, -1, -1, -1, itemID, -cost, -1);
    } else {
        TrackingLog::GetInstance()->AddEntry(0x7a2, -1, -1, -1, -1, -1, -1, itemID, -1, -1, -1, -cost, -1);
    }

    m_unk_0 -= cost;
    CGameProgress::GetInstance()->Save();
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

    int profileXp = MpProfile::GetInstance()->m_unk_20;
    int level = MpManager::GetInstance()->MP_GetPlayerLevel(profileXp);
    if (MpManager::GetInstance()->IsOnline()) {
        XPlayerLeaderBoard* leaderboard =
            static_cast<XPlayerLeaderBoard*>(XPlayerManager::GetInstance()->m_online->m_unk_4);
        int onlineXp = leaderboard->getCurrentPlayerLeaderboardXP();
        level = MpManager::GetInstance()->MP_GetPlayerLevel(onlineXp);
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
        MpManager* mp = MpManager::GetInstance();
        if (mp->m_unk_0 == 0) {
            const int xp = MpProfile::GetInstance()->m_unk_20;
            level = MpManager::GetInstance()->MP_GetPlayerLevel(xp);
        } else {
            level = mp->MP_GetPlayerLevel(mp->m_unk_4510[mp->m_unk_4]->m_unk_34);
        }
    }

    if (IsPurchasedItem(this, itemID)) {
        return true;
    }

    return IsUnlockAvailable(itemID, level, true);
}

unsigned char CUpgradesManager::IsXMagUnlocked(int weaponType) const
{
    int unlockIndex;
    switch (weaponType) {
    case 1:
    case 2:
        unlockIndex = 0x18;
        break;
    case 3:
    case 4:
        unlockIndex = 0x19;
        break;
    case 7:
        unlockIndex = 0x1a;
        break;
    case 5:
    case 6:
        unlockIndex = 0x1b;
        break;
    case 8:
        unlockIndex = 0x1c;
        break;
    case 9:
        unlockIndex = 0x1d;
        break;
    default:
        return false;
    }
    return IsPurchasedItem(this, unlockIndex);
}

bool CUpgradesManager::IsItemAvailableForPurchase(int itemID) const
{
    int onlineLevel = 1;
    if (MpManager::GetInstance()->IsOnline()) {
        XPlayerLeaderBoard* leaderboard =
            static_cast<XPlayerLeaderBoard*>(XPlayerManager::GetInstance()->m_online->m_unk_4);
        int onlineXp = leaderboard->getCurrentPlayerLeaderboardXP();
        onlineLevel = MpManager::GetInstance()->MP_GetPlayerLevel(onlineXp);
    }

    int profileXp = MpProfile::GetInstance()->m_unk_20;
    int profileLevel = MpManager::GetInstance()->MP_GetPlayerLevel(profileXp);

    if (itemID < 0 || itemID >= 69) {
        printf("assert %s failed(%d) %s\n", kItemRangeAssert, 0x644, kUpgradesManagerFile);
    }

    return !(itemID > 0x17 && m_unk_10[itemID - 0x18] != 0)
        && !IsUnlockAvailable(itemID, profileLevel > onlineLevel ? onlineLevel : profileLevel, true);
}

void CUpgradesManager::LevelUp(int level)
{
    const int index = level - 1;
    SLevelUpAwards awards;
    awards.m_unk_0 = LEVEL_UP_AWARDS_ONLINE[index].m_unk_0;
    awards.m_unk_4 = LEVEL_UP_AWARDS_ONLINE[index].m_unk_4;
    awards.m_unk_8 = LEVEL_UP_ITEMS_ONLINE[index];
    awards.m_unk_C = LEVEL_UP_AMOUNTS_ONLINE[index];
    GiveAwardsAndUnlocks(awards);
    GiveRewardLevelUp(level);
}

void CUpgradesManager::GiveAwardsAndUnlocks(const SLevelUpAwards& awards)
{
    if (awards.m_unk_8 >= 0 && awards.m_unk_C > 0) {
        AwardItem(awards.m_unk_8, awards.m_unk_C);
    }

    if (awards.m_unk_0 >= 0) {
        TrackingLog::GetInstance()->AddEntry(0x7a4, -1, -1, -1, -1, -1, -1, -1, -1, awards.m_unk_0, -1, -1, -1);
    }

    if (awards.m_unk_4 >= 0) {
        TrackingLog::GetInstance()->AddEntry(0x7a5, -1, -1, -1, -1, -1, -1, -1, -1, -1, awards.m_unk_4, -1, -1);
    }
}

bool CUpgradesManager::AwardItem(int itemID, int amount)
{
    if (itemID < 0 || itemID >= 69) {
        printf("assert %s failed(%d) %s\n",
            "eItemID >= 0 && eItemID < E_ITEM_ID_COUNT", 0x4f1,
            "/Developer/Gameloft/9mm/trunk/prj/MacOsx/../../src/Game/Progress/UpgradesManager.cpp");
    }

    if (itemID >= 0 && itemID <= 5) {
        BuyArmor(itemID / 2, amount);
    } else if (itemID >= 6 && itemID <= 15) {
        BuyWeaponBullets(itemID, 6);
    } else if (itemID >= 16 && itemID <= 23) {
        BuyExplosiveBullets((itemID - 16) / 2, amount);
    } else if (itemID >= 24 && itemID <= 68) {
        m_unk_10[itemID - 24] = 1;
    }
    return true;
}

void CUpgradesManager::BuyArmor(int armorType, int armorCount)
{
    m_armorManager->SetArmorCount(
        armorType, m_armorManager->GetArmorCount(armorType) + armorCount);
    if (!MpManager::GetInstance()->IsMultiplayerGame()) {
        m_armorManager->ActivateSpecificArmor(armorType, true);
    }
}

void CUpgradesManager::GiveRewardKill(bool kill, bool headshot)
{
    int reward = headshot ? 2 : 1;
    if (kill) {
        reward += 2;
    }
    CGameProgress::GetInstance()->m_trophyManager.OnMoneyReceived(reward);
    m_unk_0 += reward;
}

void CUpgradesManager::GiveRewardAchievement()
{
    CGameProgress::GetInstance()->m_trophyManager.OnMoneyReceived(20);
    m_unk_0 += 20;
}

void CUpgradesManager::MoneyBuyingSuccess(int moneyPack)
{
    m_unk_0 += MONEY_PACK_PRICES[moneyPack][1];
    Menus::ShowTransactionSuccessfulMessage();
    const int moneyGain = MONEY_PACK_PRICES[moneyPack][1];
    TrackingLog::GetInstance()->AddEntry(
        0x7a1, -1, -1, -1, -1, -1, moneyPack, -1, -1, -1, -1, moneyGain, -1);
    CGameProgress::GetInstance()->Save();
}

void CUpgradesManager::GiveRewardLevelWin(int level)
{
    const int won = m_unk_4;
    const int mask = 1 << level;
    if (won & mask) {
        return;
    }
    m_unk_4 = won | mask;
    CGameProgress::GetInstance()->m_trophyManager.OnMoneyReceived(20);
    m_unk_0 += 20;
}

CUpgradesManager::CUpgradesManager()
{
    m_armorManager = new CArmorManager();
    m_bulletsManager = new CBulletsManager();
    Reset();
}

CUpgradesManager::~CUpgradesManager()
{
    CBulletsManager *bulletsManager = m_bulletsManager;
    if (bulletsManager) {
        delete bulletsManager;
        m_bulletsManager = 0;
    }
    CArmorManager *armorManager = m_armorManager;
    if (armorManager) {
        delete armorManager;
        m_armorManager = 0;
    }
}

void CUpgradesManager::Init()
{
    memset(LEVEL_UP_AWARDS_ONLINE, -1, 0x480);
    memset(LEVEL_UP_AWARDS_LOCAL, -1, 0x480);

    for (int index = -6; index != 39; ++index) {
        const int level = index + 30;
        if (static_cast<unsigned int>(index) <= 0x17) {
            LEVEL_UP_AWARDS_ONLINE[LEVEL_REQUIREMENTS_ONLINE[index + 6]].m_unk_0 = level;
            LEVEL_UP_AWARDS_LOCAL[LEVEL_REQUIREMENTS_LOCAL[index + 6]].m_unk_0 = level;
        } else if (static_cast<unsigned int>(index - 0x18) <= 0xe) {
            LEVEL_UP_AWARDS_ONLINE[LEVEL_REQUIREMENTS_ONLINE[index + 6]].m_unk_4 = level;
            LEVEL_UP_AWARDS_LOCAL[LEVEL_REQUIREMENTS_LOCAL[index + 6]].m_unk_4 = level;
        }
    }

    CalculateMonies();
    CalculateCosts();
    StoreKitConnector::Create();
}

namespace {

inline const char *GetText(int id)
{
    const CStrings *strings = Application::GetInstance()->m_unk_44;
    return strings->m_unk_0 + strings->m_unk_4[id];
}

void CalculateCosts()
{
    static const int ITEM_COST_ID[69] = {
    989, 990, 991, 992, 993, 994, 964, 965, 966, 967, 968, 969, 970, 971, 987,
    988, 972, 973, 974, 975, 976, 977, 978, 979, 980, 982, 981, 983, 984, 985,
    986, 995, 1013, 996, 1002, 998, 1007, 1000, 1009, 1017, 1014, 1016, 1001, 1010, 1004,
    1015, 997, 1006, 1011, 1012, 1003, 999, 1008, 1005, 1027, 1028, 1029, 1030, 1031, 1032,
    1021, 1022, 1023, 1018, 1019, 1020, 1024, 1025, 1026,
};
    for (int i = 0; i < 69; ++i) {
        char text[32];
        GXCharToChar(text, GetText(ITEM_COST_ID[i]), false);
        sscanf(text, "%d", &ITEM_COST[i]);
    }
}

void CalculateMonies()
{
    static const int ITEM_COST_ID[5] = { 959, 960, 961, 962, 963 };
    for (int i = 0; i < 5; ++i) {
        char text[32];
        GXCharToChar(text, GetText(ITEM_COST_ID[i]), false);
        sscanf(text, "%d", &MONEY_PACK_PRICES[i][1]);
    }
}

}

void CUpgradesManager::Reset()
{
    m_unk_0 = 0;
    m_unk_4 = 0;
    m_armorManager->Reset();
    m_bulletsManager->Reset();
    memset(m_unk_10, 0, 45);
    m_unk_3D = true;
}

void CUpgradesManager::Save(CMemoryStream &memoryStream)
{
    memoryStream.WriteInt(m_unk_0);
    memoryStream.WriteInt(m_unk_4);
    m_armorManager->Save(memoryStream);
    m_bulletsManager->Save(memoryStream);
    memoryStream.WriteData(m_unk_10, 0x2d);
}

void CUpgradesManager::Load(CMemoryStream &memoryStream)
{
    m_unk_0 = memoryStream.ReadInt();
    m_unk_4 = memoryStream.ReadInt();
    m_armorManager->Load(memoryStream);
    m_bulletsManager->Load(memoryStream);
    memoryStream.ReadData(m_unk_10, 0x2d);
    m_unk_3D = 0;
}

bool CUpgradesManager::CanUseAppstore() const
{
    return StoreKitConnector::CanBuyItems();
}

void CUpgradesManager::BuyGameMoney(int value)
{
    if (!StoreKitConnector::BuyItem(value)) {
        Menus::ShowTransactionFailedMessage(0);
    }
}

void CUpgradesManager::MoneyBuyingFailiure(int value)
{
    Menus::ShowTransactionFailedMessage(value);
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
        CGameProgress::GetInstance()->m_trophyManager.OnMoneyReceived(reward);
        m_unk_0 += reward;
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

bool CUpgradesManager::IsUnlockAvailable(int value, int value2, bool enabled) const
{
    if (static_cast<unsigned int>(value) >= 0x45) printf("assert %s failed(%d) %s\n", "eUnlockID >= 0 && eUnlockID < E_ITEM_ID_COUNT", 0x62c, "/Developer/Gameloft/9mm/trunk/prj/MacOsx/../../src/Game/Progress/UpgradesManager.cpp");
    int number = 0;
    CGameSettings **gameSettings = static_cast<CGameSettings **>(&CGameSettings::Singleton);
    if (0x1e <= value) {
        if (!CGameSettings::Singleton) printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x35, "../../src/GameSettings.h");
        number = 1;
        if (!(*gameSettings)->m_unk_5C) number = LEVEL_REQUIREMENTS_ONLINE[value - 24] <= value2;
    }
    return number;
}

int CUpgradesManager::GetAchievementReward()
{
    return 0x14;
}

SLevelUpAwards CUpgradesManager::GetAwardsForLevel(int level, bool) const
{
    int index = level - 1;
    SLevelUpAwards awards = LEVEL_UP_AWARDS_ONLINE[index];
    awards.m_unk_8 = LEVEL_UP_ITEMS_ONLINE[index];
    awards.m_unk_C = LEVEL_UP_AMOUNTS_ONLINE[index];
    return awards;
}

int CUpgradesManager::GetItemCost(int itemID) const
{
    return ITEM_COST[itemID];
}

bool CUpgradesManager::CanAffordItem(int itemID) const
{
    return m_unk_0 >= ITEM_COST[itemID];
}

int CUpgradesManager::GetFakeMoneyGainFromRealMoneyPack(int pack) const
{
    return MONEY_PACK_PRICES[pack][1];
}

bool CUpgradesManager::SyncValues(bool enabled, bool enabled2, int &value, int &value2, int &value3, int &value4, int &value5, int &value6, int &value7, int &value8, int &value9, int &value10, int &value11, int &value12, int &value13, int &value14, int &value15, int &value16)
{
    return 0;
}

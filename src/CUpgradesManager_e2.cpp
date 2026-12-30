#include "game/CUpgradesManager.h"
#include "game/CArmorManager.h"
#include "game/CBulletsManager.h"
#include "game/CGameProgress.h"
#include "game/MpManager.h"
#include "game/SLevelUpAwards.h"
#include "game/StoreKitConnector.h"
#include "game/TrackingLog.h"
#include "functions.h"
#include "globals.h"

namespace {
void CalculateMonies();
void CalculateCosts();
extern int LEVEL_REQUIREMENTS_ONLINE[] __asm("__ZN12_GLOBAL__N_1L25LEVEL_REQUIREMENTS_ONLINEE");
extern int LEVEL_REQUIREMENTS_LOCAL[] __asm("__ZN12_GLOBAL__N_1L24LEVEL_REQUIREMENTS_LOCALE");
extern int LEVEL_UP_ITEMS_ONLINE[] __asm("__ZN12_GLOBAL__N_1L21LEVEL_UP_ITEMS_ONLINEE");
extern int LEVEL_UP_AMOUNTS_ONLINE[] __asm("__ZN12_GLOBAL__N_1L23LEVEL_UP_AMOUNTS_ONLINEE");
extern SLevelUpAwards LEVEL_UP_AWARDS_ONLINE[] __asm("__ZN12_GLOBAL__N_122LEVEL_UP_AWARDS_ONLINEE");
extern SLevelUpAwards LEVEL_UP_AWARDS_LOCAL[] __asm("__ZN12_GLOBAL__N_121LEVEL_UP_AWARDS_LOCALE");

extern int MONEY_PACK_PRICES[5][2] __asm("__ZN12_GLOBAL__N_1L17MONEY_PACK_PRICESE");
}

namespace Menus {
void ShowTransactionSuccessfulMessage();
}

static inline CGameProgress* GetGameProgress()
{
    if (!CGameProgress::Singleton[0]) {
        printf("assert %s failed(%d) %s\n",
            "0 != Singleton", 27, "../../src/GameProgress.h");
    }
    return CGameProgress::Singleton[0];
}

static inline MpManager* GetMpManager()
{
    if (!MpManager::Singleton) {
        printf("assert %s failed(%d) %s\n",
            "0 != Singleton", 110, "../../src/MultiplayerManager/MpManager.h");
    }
    return MpManager::Singleton;
}

static inline TrackingLog* GetTrackingLog()
{
    if (!TrackingLog::Singleton[0]) {
        printf("assert %s failed(%d) %s\n",
            "0 != Singleton", 67,
            "/Developer/Gameloft/9mm/trunk/prj/MacOsx/../../src/Game/Progress/TrackingLog.h");
    }
    return TrackingLog::Singleton[0];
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
    case 9:
        unlockIndex = 0x1d;
        break;
    case 8:
        unlockIndex = 0x1c;
        break;
    default:
        return false;
    }
    return m_unk_10[unlockIndex - 0x18];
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

bool CUpgradesManager::AwardItem(int itemID, int amount)
{
    if (static_cast<unsigned int>(itemID) > 0x44) {
        printf("assert %s failed(%d) %s\n",
            "eItemID >= 0 && eItemID < E_ITEM_ID_COUNT", 0x4f1,
            "/Developer/Gameloft/9mm/trunk/prj/MacOsx/../../src/Game/Progress/UpgradesManager.cpp");
    }

    if (static_cast<unsigned int>(itemID) <= 5) {
        BuyArmor(itemID / 2, amount);
    } else if (static_cast<unsigned int>(itemID - 6) <= 9) {
        BuyWeaponBullets(itemID, 6);
    } else if (static_cast<unsigned int>(itemID - 16) <= 7) {
        BuyExplosiveBullets((itemID - 16) / 2, amount);
    } else if (static_cast<unsigned int>(itemID - 24) <= 44) {
        m_unk_10[itemID - 24] = 1;
    }
    return true;
}

void CUpgradesManager::BuyArmor(int armorType, int armorCount)
{
    m_armorManager->SetArmorCount(
        armorType, m_armorManager->GetArmorCount(armorType) + armorCount);
    if (!GetMpManager()->IsMultiplayerGame()) {
        m_armorManager->ActivateSpecificArmor(armorType, true);
    }
}

void CUpgradesManager::GiveRewardKill(bool kill, bool headshot)
{
    int reward = headshot ? 2 : 1;
    if (kill) {
        reward += 2;
    }
    GetGameProgress()->m_trophyManager.OnMoneyReceived(reward);
    m_unk_0 += reward;
}

void CUpgradesManager::GiveRewardAchievement()
{
    GetGameProgress()->m_trophyManager.OnMoneyReceived(20);
    m_unk_0 += 20;
}

void CUpgradesManager::MoneyBuyingSuccess(int moneyPack)
{
    m_unk_0 += MONEY_PACK_PRICES[moneyPack][1];
    Menus::ShowTransactionSuccessfulMessage();
    const int moneyGain = MONEY_PACK_PRICES[moneyPack][1];
    GetTrackingLog()->AddEntry(
        0x7a1, -1, -1, -1, -1, -1, moneyPack, -1, -1, -1, -1, moneyGain, -1);
    GetGameProgress()->Save();
}

void CUpgradesManager::GiveRewardLevelWin(int level)
{
    const unsigned int rewardMask = 1U << level;
    if (m_unk_4 & rewardMask) {
        return;
    }
    m_unk_4 |= rewardMask;
    GetGameProgress()->m_trophyManager.OnMoneyReceived(20);
    m_unk_0 += 20;
}

CUpgradesManager::CUpgradesManager()
{
    m_armorManager = new CArmorManager();
    m_bulletsManager = new CBulletsManager();
    Reset();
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

void CUpgradesManager::Reset()
{
    m_unk_0 = 0;
    m_unk_4 = 0;
    m_armorManager->Reset();
    m_bulletsManager->Reset();
    __builtin_memset(m_unk_10, 0, 44);
    m_unk_10[44] = 0;
    m_unk_3D = true;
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

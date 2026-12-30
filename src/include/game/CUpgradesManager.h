#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/SLevelUpAwards.h"

// size about 0x40 (never allocated alone)
struct CUpgradesManager {
    ~CUpgradesManager(); // 0x181bb6
    CUpgradesManager(); // 0x181c14
    bool SyncValues(bool, bool, int &, int &, int &, int &, int &, int &, int &, int &, int &, int &, int &, int &, int &, int &, int &, int &); // 0x1813f6
    int GetFakeMoneyGainFromRealMoneyPack(int) const; // 0x1813fe
    bool CanAffordItem(int) const; // 0x18140e
    int GetItemCost(int) const; // 0x181428
    SLevelUpAwards GetAwardsForLevel(int, bool) const; // 0x181438
    static int GetAchievementReward(); // 0x181484
    bool IsUnlockAvailable(int, int, bool) const; // 0x18148e
    void BuyExplosiveBullets(int, int); // 0x181524
    void BuyWeaponBullets(int, int); // 0x181656
    void GiveRewardLevelUp(int); // 0x1817c0
    void MoneyBuyingFailiure(int); // 0x1818a4
    void BuyGameMoney(int); // 0x1818b4
    bool CanUseAppstore() const; // 0x1818d8
    void Load(CMemoryStream &); // 0x1818e8
    void Save(CMemoryStream &); // 0x18194c
    void Reset(); // 0x1819b4
    void Init(); // 0x181b0a
    void GiveRewardLevelWin(int); // 0x181c86
    void MoneyBuyingSuccess(int); // 0x181cfc
    void GiveRewardAchievement(); // 0x181e04
    void GiveRewardKill(bool, bool); // 0x181e64
    void BuyArmor(int, int); // 0x181ed8
    bool AwardItem(int, int); // 0x181f7c
    void GiveAwardsAndUnlocks(const SLevelUpAwards &); // 0x18203a
    void LevelUp(int); // 0x1821c0
    bool IsItemAvailableForPurchase(int) const; // 0x182224
    unsigned char IsXMagUnlocked(int) const; // 0x1823ce
    bool IsItemUnlocked(int, int) const; // 0x182418
    bool IsItemLockedForPurchase(int) const; // 0x18258e
    bool BuyItem(int); // 0x182784

    int m_unk_0; // +0x0
    int m_unk_4; // +0x4
    CArmorManager *m_armorManager; // +0x8
    CBulletsManager *m_bulletsManager; // +0xC
    unsigned char m_unk_10[45]; // +0x10
    bool m_unk_3D; // +0x3D
    char pad_3E[2]; // +0x3E
};
SIZE_IS(CUpgradesManager, 0x40); // estimated
AT(CUpgradesManager, m_unk_0, 0x0);
AT(CUpgradesManager, m_bulletsManager, 0xC);
AT(CUpgradesManager, m_unk_3D, 0x3D);

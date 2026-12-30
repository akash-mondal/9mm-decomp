#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

// size about 0x98 (never allocated alone)
struct CTrophyManager {
    ~CTrophyManager(); // 0x1801a4
    CTrophyManager(); // 0x18031c
    bool SyncValues(bool, bool, int &, int &); // 0x17fd32
    void SaveMp(int &, int &); // 0x17fe4e
    void LoadMp(int, int, int, int, int); // 0x17fe66
    void OnSpLevelFail(); // 0x17fe8c
    void OnBulletDamage(); // 0x17fe9c
    void OnInterrogationStart(); // 0x17feac
    void OnMpDeath(); // 0x17feb8
    void OnFire(); // 0x17febe
    void OnFirePerPellet(); // 0x17feca
    void OnHit(); // 0x17fed6
    int *GetLevelStatistics(); // 0x17fee2
    std::vector<int> &GetAchievementsThisLevel(); // 0x17feee
    int GetTrophyCount(); // 0x17fefc
    void OnMoneyReceived(int); // 0x17ff06
    bool IsTrophyUnlocked(int) const; // 0x17ff1e
    void OnBulletTimeStart(); // 0x17ff5e
    void Save(CMemoryStream &); // 0x17ff8a
    void Load(CMemoryStream &); // 0x1800aa
    void SaveCheckpoint(CMemoryStream &); // 0x180100
    void OnBulletTimeEnd(); // 0x180176
    void OnMpMatchStarted(); // 0x1801b4
    void OnSpLevelStart(); // 0x1801f6
    void Reset(); // 0x18024e
    void LoadCheckpoint(CMemoryStream &); // 0x18037e
    void OnSpLevelRestart(); // 0x1804ba
    void OnXpGained(int); // 0x1804da
    void UnlockTrophy(int); // 0x1805cc
    void UnlockStoryAchievement(int); // 0x180730
    void OnMpKill(bool); // 0x1807bc
    void OnSpKill(bool, bool, int); // 0x180a84
    void OnMpMatchEnded(bool, int); // 0x180d86
    void OnAmmoPickup(int); // 0x180eb2
    void OnWeaponPickup(int); // 0x180ed8
    void OnObjectDestroyed(); // 0x180f68
    void OnInterrogationMistake(); // 0x180f96
    void OnInterrogationEnd(); // 0x180fb2
    void OnDodgeBullet(); // 0x180fda
    void OnSpLevelSuccess(); // 0x181052

    bool m_unk_0[36]; // +0x0
    unsigned short m_unk_24; // +0x24
    int m_unk_28; // +0x28
    int m_unk_2C; // +0x2C
    int m_unk_30; // +0x30
    char pad_34[4]; // +0x34
    bool m_unk_38; // +0x38
    bool m_unk_39; // +0x39
    int m_unk_3C; // +0x3C
    int m_unk_40; // +0x40
    int m_unk_44; // +0x44
    bool m_unk_48; // +0x48
    bool m_unk_49; // +0x49
    int m_unk_4C; // +0x4C
    int m_unk_50; // +0x50
    int m_unk_54; // +0x54
    int m_unk_58; // +0x58
    int m_unk_5C; // +0x5C
    int m_unk_60; // +0x60
    int m_levelStatistics; // +0x64
    int m_unk_68; // +0x68
    int m_unk_6C; // +0x6C
    int m_unk_70; // +0x70
    int m_unk_74; // +0x74
    int m_unk_78; // +0x78
    int m_unk_7C; // +0x7C
    int m_unk_80; // +0x80
    int m_unk_84; // +0x84
    std::vector<int> m_achievementsThisLevel; // +0x88
    bool m_unk_94; // +0x94
    char pad_95[3]; // +0x95
};
SIZE_IS(CTrophyManager, 0x98); // estimated
AT(CTrophyManager, m_unk_0, 0x0);
AT(CTrophyManager, m_unk_54, 0x54);
AT(CTrophyManager, m_unk_94, 0x94);

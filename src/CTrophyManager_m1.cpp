// CTrophyManager_m1.cpp
#include "game/CTrophyManager.h"

#include "game/CGameProgress.h"
#include "game/CUpgradesManager.h"
#include "game/TrackingLog.h"
#include "game/MpManager.h"
#include "game/MpProfile.h"
#include "game/CBulletTime.h"
#include "game/XPlayerManager.h"
#include "game/XPlayerLeaderBoard.h"
#include <cstdio>

namespace Menus {
void OnAchievementEarned(int);

}
extern "C" void fn_0017ffe3(const std::vector<int> &);

static inline void AssertSingleton(const void *ptr, int line, const char *file)
{
    if (!ptr)
        std::printf("assert %s failed(%d) %s\n", "0 != Singleton", line, file);
}

static inline int GetCurrentPlayerLevel()
{
    AssertSingleton(MpManager::Singleton, 0x6e, "../../src/MultiplayerManager/MpManager.h");
    int xp;
    if (MpManager::Singleton->IsOnline()) {
        AssertSingleton(XPlayerManager::Singleton, 0xc9, "../../src/IO/Network/XPlayerManager/XPlayerManager.h");
        XPlayerLeaderBoard *leaderboard = reinterpret_cast<XPlayerLeaderBoard **>(XPlayerManager::Singleton->m_online)[1];
        xp = leaderboard->getCurrentPlayerLeaderboardXP();
    } else {
        AssertSingleton(MpProfile::Singleton, 0x11, "../../src/MultiplayerManager/MpProfile.h");
        xp = MpProfile::Singleton->m_unk_20;
    }
    AssertSingleton(MpManager::Singleton, 0x6e, "../../src/MultiplayerManager/MpManager.h");
    return MpManager::Singleton->MP_GetPlayerLevel(xp);
}

void CTrophyManager::OnSpLevelSuccess()
{
    if (!m_unk_0[2] && m_levelStatistics >= 1 && m_levelStatistics <= m_unk_78) {
        AssertSingleton(CGameProgress::Singleton[0], 0x1b, "../../src/GameProgress.h");
        if (CGameProgress::Singleton[0]->m_unk_0 != 3)
            UnlockTrophy(2);
    }

    if (!m_unk_0[7] && m_unk_38 && m_unk_6C >= 1) {
        AssertSingleton(CGameProgress::Singleton[0], 0x1b, "../../src/GameProgress.h");
        if (CGameProgress::Singleton[0]->m_unk_0 != 3)
            UnlockTrophy(7);
    }

    if (!m_unk_0[8] && !m_unk_39)
        UnlockTrophy(8);

    if (!m_unk_39) {
        if (!m_unk_0[10]) {
            int streak = ++m_unk_3C;
            if (!m_unk_0[9] && streak >= 5)
                UnlockTrophy(9);
            else if (streak >= 12)
                UnlockTrophy(10);
        }
    } else {
        m_unk_3C = 0;
    }

    if (!m_unk_0[0x10]) {
        AssertSingleton(CGameProgress::Singleton[0], 0x1b, "../../src/GameProgress.h");
        if (CGameProgress::Singleton[0]->m_unk_0 == 3 && m_unk_49)
            UnlockTrophy(0x10);
    }

    int stat80 = m_unk_80;
    int level = GetCurrentPlayerLevel();
    int stat64 = m_levelStatistics;
    AssertSingleton(CGameProgress::Singleton[0], 0x1b, "../../src/GameProgress.h");
    int difficulty = CGameProgress::Singleton[0]->m_unk_0;
    AssertSingleton(TrackingLog::Singleton[0], 0x43, "/Developer/Gameloft/9mm/trunk/prj/MacOsx/../../src/Game/Progress/TrackingLog.h");
    TrackingLog::Singleton[0]->AddEntry(0x79d, difficulty, -1, -1, stat64, level, -1, -1, -1, -1, -1, stat80, -1);
}

void CTrophyManager::OnSpKill(bool headshot, bool melee, int weaponID)
{
    if (!m_unk_0[0] && melee && ++m_unk_28 >= 10)
        UnlockTrophy(0);

    if (!m_unk_0[1] && headshot && ++m_unk_2C >= 50)
        UnlockTrophy(1);

    if (!m_unk_0[5]) {
        AssertSingleton(CBulletTime::Singleton, 0x10, "../../src/Game/Gameplay/BulletTime.h");
        if (CBulletTime::Singleton->IsActive()) {
            int kills = ++m_unk_44;
            if (!m_unk_0[4] && kills >= 3)
                UnlockTrophy(4);
            else if (kills >= 5)
                UnlockTrophy(5);
        }
    }

    if (!m_unk_0[7]
        && weaponID != 0x235d && weaponID != 0x239e && weaponID != 0x23c3
        && weaponID != 0x238e && weaponID != 0x23c2 && weaponID != 0x13a1 && weaponID != 0x23c4) {
        m_unk_38 = false;
    }

    ++m_levelStatistics;
    if (headshot)
        ++m_unk_78;

    int level = GetCurrentPlayerLevel();
    AssertSingleton(CGameProgress::Singleton[0], 0x1b, "../../src/GameProgress.h");
    int difficulty = CGameProgress::Singleton[0]->m_unk_0;
    AssertSingleton(TrackingLog::Singleton[0], 0x43, "/Developer/Gameloft/9mm/trunk/prj/MacOsx/../../src/Game/Progress/TrackingLog.h");
    TrackingLog::Singleton[0]->AddEntry(0x79f, difficulty, -1, -1, -1, level, -1, -1, -1, -1, -1, -1, -1);
}

void CTrophyManager::OnMpKill(bool headshot)
{
    if (!m_unk_0[0x1a]) {
        int kills = ++m_unk_60;
        if (!m_unk_0[0x15] && kills >= 10)
            UnlockTrophy(0x15);
        else if (!m_unk_0[0x16] && kills >= 50)
            UnlockTrophy(0x16);
        else if (!m_unk_0[0x17] && kills >= 100)
            UnlockTrophy(0x17);
        else if (!m_unk_0[0x18] && kills >= 1000)
            UnlockTrophy(0x18);
        else if (!m_unk_0[0x19] && kills >= 5000)
            UnlockTrophy(0x19);
        else if (kills >= 10000)
            UnlockTrophy(0x1a);
    }

    if (!m_unk_0[0x1b] && ++m_unk_4C >= 10)
        UnlockTrophy(0x1b);

    if (!m_unk_0[0x1c]) {
        AssertSingleton(MpManager::Singleton, 0x6e, "../../src/MultiplayerManager/MpManager.h");
        int streak = reinterpret_cast<int *>(MpManager::Singleton->m_unk_4510[MpManager::Singleton->m_unk_4])[0x11] + 1;
        if (streak >= 10)
            UnlockTrophy(0x1c);
    }

    if (reinterpret_cast<unsigned char *>(&m_unk_24)[1]) {
        ++m_levelStatistics;
        if (headshot)
            ++m_unk_78;
    } else if (headshot) {
        if (++m_unk_50 >= 100)
            UnlockTrophy(0x25);
        ++m_levelStatistics;
        ++m_unk_78;
    } else {
        ++m_levelStatistics;
    }

    AssertSingleton(MpManager::Singleton, 0x6e, "../../src/MultiplayerManager/MpManager.h");
    MpManager *mp = MpManager::Singleton;
    int level = mp->MP_GetPlayerLevel(reinterpret_cast<int *>(mp->m_unk_4510[mp->m_unk_4])[0xd]);
    AssertSingleton(MpManager::Singleton, 0x6e, "../../src/MultiplayerManager/MpManager.h");
    int mapID = MpManager::Singleton->m_unk_8;
    AssertSingleton(TrackingLog::Singleton[0], 0x43, "/Developer/Gameloft/9mm/trunk/prj/MacOsx/../../src/Game/Progress/TrackingLog.h");
    TrackingLog::Singleton[0]->AddEntry(0x7a0, -1, mapID, -1, -1, level, -1, -1, -1, -1, -1, -1, -1);
}

void CTrophyManager::UnlockTrophy(int trophyID)
{
    if (static_cast<unsigned int>(trophyID) >= 0x26u) {
        std::printf("assert %s failed(%d) %s\n",
            "eTrophyID >= 0 && eTrophyID < E_TROPHY_ID_COUNT",
            0x213,
            "/Developer/Gameloft/9mm/trunk/prj/MacOsx/../../src/Game/Progress/TrophyManager.cpp");
    }

    if (m_unk_0[trophyID])
        return;

    m_unk_0[trophyID] = true;
    m_achievementsThisLevel.push_back(trophyID);
    fn_0017ffe3(m_achievementsThisLevel);

    AssertSingleton(CGameProgress::Singleton[0], 0x1b, "../../src/GameProgress.h");
    CGameProgress::Singleton[0]->m_upgradesManager.GiveRewardAchievement();
    Menus::OnAchievementEarned(trophyID);
    int reward = CUpgradesManager::GetAchievementReward();

    AssertSingleton(TrackingLog::Singleton[0], 0x43, "/Developer/Gameloft/9mm/trunk/prj/MacOsx/../../src/Game/Progress/TrackingLog.h");
    TrackingLog::Singleton[0]->AddEntry(0x7a3, -1, -1, -1, -1, -1, -1, -1, trophyID, -1, -1, reward, -1);
}

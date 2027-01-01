// CTrophyManager_m1.cpp
#include "game/CTrophyManager.h"

#include "game/CGameProgress.h"
#include "game/CUpgradesManager.h"
#include "game/MpManager.h"
#include "game/MpProfile.h"
#include "game/CBulletTime.h"
#include "game/XPlayerManager.h"
#include "game/XPlayerLeaderBoard.h"
#define SOURCE_ROOT "/Developer/Gameloft/9mm/trunk/prj/MacOsx/"
#include "game/TrackingLog.h"
#include "game/CMemoryStream.h"
#include "anon/AchievementPerLevelData.h"
#include "glitch/IDevice.h"
#include "glitch/io/IFileSystem.h"
#include "glitch/io/IWriteFile.h"
#include <cstdio>

namespace Menus {
void OnAchievementEarned(int);

}

extern glitch::IDevice *g_device;

bool AchievementPerLevelData::Save(const std::vector<int> &achievements)
{
    CMemoryStream data(0x400);
    data.WriteInt(achievements.size());
    if (achievements.size() != 0)
        data.WriteData(&achievements[0], achievements.size() * sizeof(int));

    glitch::io::IWriteFile *file = g_device->m_fileSystem->createAndWriteFile(FILE_NAME);
    if (!file)
        return false;
    file->write(data.m_unk_0, data.m_unk_8);
    file->drop();
    return true;
}

void CTrophyManager::SaveCheckpoint(CMemoryStream &stream)
{
    stream.WriteInt(m_unk_30);
    stream.WriteBool(m_unk_38);
    stream.WriteBool(m_unk_39);
    stream.WriteBool(m_unk_49);
    stream.WriteData(&m_levelStatistics, 0x20);
    AchievementPerLevelData::Save(m_achievementsThisLevel);
}

void CTrophyManager::OnSpLevelSuccess()
{
    if (!m_unk_0[2] && m_levelStatistics >= 1 && m_levelStatistics <= m_unk_78) {
        if (CGameProgress::GetInstance()->m_unk_0 != 3)
            UnlockTrophy(2);
    }

    if (!m_unk_0[7] && m_unk_38 && m_unk_6C >= 1) {
        if (CGameProgress::GetInstance()->m_unk_0 != 3)
            UnlockTrophy(7);
    }

    if (!m_unk_0[8] && !m_unk_39)
        UnlockTrophy(8);

    if (m_unk_39) {
        m_unk_3C = 0;
    } else if (!m_unk_0[10]) {
        int streak = ++m_unk_3C;
        const bool isShortStreak = !m_unk_0[9] && streak >= 5;
        if (isShortStreak)
            UnlockTrophy(9);
        else if (streak >= 12)
            UnlockTrophy(10);
    }

    if (!m_unk_0[0x10]) {
        if (CGameProgress::GetInstance()->m_unk_0 == 3 && m_unk_49)
            UnlockTrophy(0x10);
    }

    int stat80 = m_unk_80;
    int xp;
    if (MpManager::GetInstance()->IsOnline()) {
        XPlayerLeaderBoard *leaderboard = reinterpret_cast<XPlayerLeaderBoard **>(XPlayerManager::GetInstance()->m_online)[1];
        xp = leaderboard->getCurrentPlayerLeaderboardXP();
    } else {
        xp = MpProfile::GetInstance()->m_unk_20;
    }
    int level = MpManager::GetInstance()->MP_GetPlayerLevel(xp);
    int stat64 = m_levelStatistics;
    int difficulty = CGameProgress::GetInstance()->m_unk_0;
    TrackingLog::GetInstance()->AddEntry(0x79d, difficulty, -1, -1, stat64, level, -1, -1, -1, -1, -1, stat80, -1);
}

void CTrophyManager::OnSpKill(bool headshot, bool melee, int weaponID)
{
    if (!m_unk_0[0] && melee && ++m_unk_28 >= 10)
        UnlockTrophy(0);

    if (!m_unk_0[1] && headshot && ++m_unk_2C >= 50)
        UnlockTrophy(1);

    if (!m_unk_0[5]) {
        if (CBulletTime::GetInstance()->IsActive()) {
            const int kills = ++m_unk_44;
            const bool isFirstGoal = !m_unk_0[4] && kills >= 3;
            if (isFirstGoal)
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

    int xp;
    if (MpManager::GetInstance()->IsOnline()) {
        XPlayerLeaderBoard *leaderboard = reinterpret_cast<XPlayerLeaderBoard **>(XPlayerManager::GetInstance()->m_online)[1];
        xp = leaderboard->getCurrentPlayerLeaderboardXP();
    } else {
        xp = MpProfile::GetInstance()->m_unk_20;
    }
    int level = MpManager::GetInstance()->MP_GetPlayerLevel(xp);
    int difficulty = CGameProgress::GetInstance()->m_unk_0;
    TrackingLog::GetInstance()->AddEntry(0x79f, difficulty, -1, -1, -1, level, -1, -1, -1, -1, -1, -1, -1);
}

static inline bool tierReached(bool locked, int kills, int need)
{
    return !locked && kills >= need;
}

void CTrophyManager::OnMpKill(bool headshot)
{
    if (!m_unk_0[0x1a]) {
        int kills = ++m_unk_60;
        const bool hasEnoughKills = tierReached(m_unk_0[0x15], kills, 10);
        if (hasEnoughKills)
            UnlockTrophy(0x15);
        else if (tierReached(m_unk_0[0x16], kills, 50))
            UnlockTrophy(0x16);
        else if (tierReached(m_unk_0[0x17], kills, 100))
            UnlockTrophy(0x17);
        else if (tierReached(m_unk_0[0x18], kills, 1000))
            UnlockTrophy(0x18);
        else if (tierReached(m_unk_0[0x19], kills, 5000))
            UnlockTrophy(0x19);
        else if (kills >= 10000)
            UnlockTrophy(0x1a);
    }

    if (!m_unk_0[0x1b] && ++m_unk_4C >= 10)
        UnlockTrophy(0x1b);

    if (!m_unk_0[0x1c]) {
        MpManager *mp = MpManager::GetInstance();
        int streak = reinterpret_cast<int *>(mp->m_unk_4510[mp->m_unk_4])[0x11] + 1;
        if (streak >= 10)
            UnlockTrophy(0x1c);
    }

    if (!reinterpret_cast<unsigned char *>(&m_unk_24)[1] && headshot) {
        if (++m_unk_50 >= 100)
            UnlockTrophy(0x25);
    }
    ++m_levelStatistics;
    if (headshot)
        ++m_unk_78;

    MpManager *mp = MpManager::GetInstance();
    int level = mp->MP_GetPlayerLevel(reinterpret_cast<int *>(mp->m_unk_4510[mp->m_unk_4])[0xd]);
    int mapID = MpManager::GetInstance()->m_unk_8;
    TrackingLog::GetInstance()->AddEntry(0x7a0, -1, mapID, -1, -1, level, -1, -1, -1, -1, -1, -1, -1);
}

void CTrophyManager::UnlockTrophy(int trophyID)
{
    int id = trophyID;
    if (static_cast<unsigned int>(id) >= 0x26u) {
        std::printf("assert %s failed(%d) %s\n",
            "eTrophyID >= 0 && eTrophyID < E_TROPHY_ID_COUNT",
            0x213,
            "/Developer/Gameloft/9mm/trunk/prj/MacOsx/../../src/Game/Progress/TrophyManager.cpp");
    }

    if (m_unk_0[id])
        return;

    m_unk_0[trophyID] = true;
    m_achievementsThisLevel.push_back(trophyID);
    AchievementPerLevelData::Save(m_achievementsThisLevel);

    CGameProgress::GetInstance()->m_upgradesManager.GiveRewardAchievement();
    Menus::OnAchievementEarned(trophyID);
    int reward = CUpgradesManager::GetAchievementReward();

    TrackingLog::GetInstance()->AddEntry(0x7a3, -1, -1, -1, -1, -1, -1, -1, trophyID, -1, -1, reward, -1);
}

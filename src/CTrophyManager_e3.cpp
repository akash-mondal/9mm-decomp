// Game/Progress/TrophyManager.cpp
#include <cstdio>

#include "std.h"

#include "game/CTrophyManager.h"
#include "game/MpManager.h"
#include "game/CGameProgress.h"
#include "game/CBulletTime.h"

void CTrophyManager::OnXpGained(int xpGained)
{
    int oldXp;
    int oldLevel;
    int newLevel;

    if (!MpManager::Singleton) {
        printf("assert %s failed(%d) %s\n",
               "0 != Singleton",
               0x6e,
               "../../src/MultiplayerManager/MpManager.h");
    }

    oldXp = MpManager::Singleton->m_unk_4510[MpManager::Singleton->m_unk_4]->m_unk_34;
    oldLevel = MpManager::Singleton->MP_GetPlayerLevel(oldXp - xpGained);
    m_unk_74 += xpGained;

    if (!MpManager::Singleton) {
        printf("assert %s failed(%d) %s\n",
               "0 != Singleton",
               0x6e,
               "../../src/MultiplayerManager/MpManager.h");
    }

    newLevel = MpManager::Singleton->MP_GetPlayerLevel(oldXp);
    while (oldLevel < newLevel) {
        ++oldLevel;
        if (!CGameProgress::Singleton[0]) {
            printf("assert %s failed(%d) %s\n",
                   "0 != Singleton",
                   0x1b,
                   "../../src/GameProgress.h");
        }
        CGameProgress::Singleton[0]->m_upgradesManager.LevelUp(oldLevel);
    }
}

void CTrophyManager::UnlockStoryAchievement(int eTrophyID)
{
    int trophy;
    switch (eTrophyID) {
    case 0:
        trophy = 0xe;
        break;
    case 1:
        trophy = 0xf;
        break;
    case 2:
        trophy = 0x11;
        break;
    case 3:
        trophy = 0x12;
        break;
    case 4:
        trophy = 0x13;
        break;
    case 5:
        trophy = 0x14;
        break;
    default:
        printf("assert %s failed(%d) %s\n",
               "eTrophyID >= 0 && eTrophyID < E_TROPHY_ID_COUNT",
               0x213,
               "/Developer/Gameloft/9mm/trunk/prj/MacOsx/../../src/Game/Progress/TrophyManager.cpp");
        trophy = -1;
        break;
    }

    if (!m_unk_0[trophy] && trophy >= 0)
        UnlockTrophy(trophy);
}

void CTrophyManager::OnMpMatchEnded(bool won, int flags)
{
    if (!m_unk_0[0x20]) {
        int matchCount = ++m_unk_54;
        if (!m_unk_0[0x1d] && matchCount > 9)
            UnlockTrophy(0x1d);
        else if (!m_unk_0[0x1e] && matchCount > 0x31)
            UnlockTrophy(0x1e);
        else if (!m_unk_0[0x1f] && matchCount > 0x63)
            UnlockTrophy(0x1f);
        else if (matchCount > 0x3e7)
            UnlockTrophy(0x20);
    }

    if (!m_unk_0[0x21] && won && (m_unk_58 |= flags) == 3)
        UnlockTrophy(0x21);

    if (!m_unk_0[0x24] && won) {
        int winCount = ++m_unk_5C;
        if (!m_unk_0[0x22] && winCount > 9)
            UnlockTrophy(0x22);
        else if (!m_unk_0[0x23] && winCount > 0x63)
            UnlockTrophy(0x23);
        else if (winCount > 0x3e7)
            UnlockTrophy(0x24);
    }
}

void CTrophyManager::OnAmmoPickup(int ammo)
{
    if (!m_unk_0[0xc] && ammo > 0x3e8)
        UnlockTrophy(0xc);
}

void CTrophyManager::OnWeaponPickup(int weaponId)
{
    if (m_unk_0[0xd] || (weaponId != 0x23d7 && weaponId != 0x23dc &&
                         weaponId != 0x23df && weaponId != 0x2365))
        return;

    if (!MpManager::Singleton) {
        printf("assert %s failed(%d) %s\n",
               "0 != Singleton",
               0x6e,
               "../../src/MultiplayerManager/MpManager.h");
    }

    if (!MpManager::Singleton->IsMultiplayerGame())
        UnlockTrophy(0xd);
}

void CTrophyManager::OnObjectDestroyed()
{
    if (!m_unk_0[6] && ++m_unk_30 > 0x14)
        UnlockTrophy(6);
}

void CTrophyManager::OnInterrogationMistake()
{
    if (!m_unk_0[0xb])
        m_unk_48 = false;
    if (!m_unk_0[0x10])
        m_unk_49 = false;
}

void CTrophyManager::OnInterrogationEnd()
{
    if (!m_unk_0[0xb] && m_unk_48)
        UnlockTrophy(0xb);
}

void CTrophyManager::OnDodgeBullet()
{
    if (m_unk_0[3])
        return;

    if (!CBulletTime::Singleton) {
        printf("assert %s failed(%d) %s\n",
               "0 != Singleton",
               0x10,
               "../../src/Game/Gameplay/BulletTime.h");
    }

    if (CBulletTime::Singleton->IsActive() && ++m_unk_40 > 9)
        UnlockTrophy(3);
}

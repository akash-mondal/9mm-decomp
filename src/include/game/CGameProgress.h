#pragma once
#include "std.h"
#include "fwd.h"
#include "game/SourceRoot.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/CTrophyManager.h"
#include "game/CUpgradesManager.h"
#include "game/CWeaponManager.h"

// size 0x3D0
struct CGameProgress {
    CGameProgress(); // 0x153732
    char *GetUid(); // 0x15362e
    void SetUid(const char *); // 0x15363c
    void Reset(); // 0x153674
    bool Save(); // 0x15381a
    bool SyncValues(const char *, int &, int &, int &, int &, int &, int &, int &, int &, int &, int &, int &, int &, int &, int &, int &, int &, int &); // 0x153978
    bool Load(); // 0x153b7c
    void AddLevelWeapons(); // 0x153d0c
    void UpdateNextLevelStartingWeapons(); // 0x153db8

    static CGameProgress *Singleton[6]; // 0x518c68
    static CGameProgress *GetInstance()
    {
        if (!Singleton[0])
            printf("assert %s failed(%d) %s\n", "0 != Singleton", 27, SOURCE_ROOT "../../src/GameProgress.h");
        return Singleton[0];
    }

    int m_unk_0; // +0x0
    int m_unk_4; // +0x4
    bool m_unk_8[12]; // +0x8
    CTrophyManager m_trophyManager; // +0x14
    CUpgradesManager m_upgradesManager; // +0xAC
    int m_unk_EC; // +0xEC
    int m_unk_F0; // +0xF0
    int m_unk_F4; // +0xF4
    int m_unk_F8; // +0xF8
    char pad_FC[100]; // +0xFC
    CWeaponManager::WeaponsState m_weaponStates[12]; // +0x160
};
SIZE_IS(CGameProgress, 0x3D0);
AT(CGameProgress, m_unk_0, 0x0);
AT(CGameProgress, m_weaponStates, 0x160);

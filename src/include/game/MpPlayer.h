#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

// size 0x98
struct MpPlayer {
    ~MpPlayer(); // 0x532e0
    MpPlayer(int, int); // 0x53372
    void ResetStatistics(); // 0x531a6
    float GetRunAnimFactor(); // 0x531ea
    float GetSprintAnimFactor(); // 0x53208
    float GetReloadAnimScale(); // 0x5322e
    float GetHealthRegenFactor(); // 0x5324c
    float GetDamageFactor(); // 0x5326a
    IComponent *GetRemotePlayerComponent(); // 0x532b8
    int GetIndexOfPositionInTime(std::vector<PlayerPosition> &, int); // 0x534aa
    glitch::core::vector3df GetPositionInTime(std::vector<PlayerPosition> &, int); // 0x534e6
    void Reset(); // 0x53696
    int GetXPGain(int); // 0x53716
    int GetPlayerLevel(); // 0x537ca
    void OnDeath(MpPlayer *, int); // 0x53822
    void OnKill(MpPlayer *, int, int); // 0x53950

    CGameObject *m_gameObject; // +0x0
    CArmorManager *m_armorManager; // +0x4
    int m_unk_8; // +0x8
    int m_unk_C; // +0xC
    int m_unk_10; // +0x10
    int m_unk_14; // +0x14
    int m_unk_18; // +0x18
    bool m_unk_1C; // +0x1C
    MpPlayer *m_unk_20; // +0x20
    MpPlayer *m_unk_24; // +0x24
    int m_unk_28; // +0x28
    int m_unk_2C; // +0x2C
    bool m_unk_30; // +0x30
    int m_unk_34; // +0x34
    int m_unk_38; // +0x38
    int m_unk_3C; // +0x3C
    int m_unk_40; // +0x40
    int m_unk_44; // +0x44
    int m_unk_48; // +0x48
    int m_unk_4C; // +0x4C
    std::vector<PlayerPosition> m_unk_50; // +0x50
    std::vector<PlayerPosition> m_unk_5C; // +0x5C
    float m_unk_68; // +0x68
    float m_unk_6C; // +0x6C
    float m_unk_70; // +0x70
    int pad_74; // +0x74
    int m_unk_78; // +0x78
    int m_unk_7C; // +0x7C
    int m_unk_80; // +0x80
    int m_unk_84; // +0x84
    int m_unk_88; // +0x88
    char pad_8C[4]; // +0x8C
    float m_unk_90; // +0x90
    unsigned char m_unk_94; // +0x94
    char pad_95[3]; // +0x95
};
SIZE_IS(MpPlayer, 0x98);
AT(MpPlayer, m_gameObject, 0x0);
AT(MpPlayer, m_unk_38, 0x38);
AT(MpPlayer, m_unk_88, 0x88);

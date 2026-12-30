#pragma once
#include "std.h"
#include "fwd.h"
#include "game/SourceRoot.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

// size 0x3C
struct MpProfile {
    MpProfile(); // 0x15353e
    bool SaveProfile(bool); // 0x153028
    bool SyncProfile(bool, int &, int &, int &, int &, int &, int &, int &); // 0x15324e
    bool LoadProfile(); // 0x153330

    static MpProfile *Singleton; // 0x518c64
    static MpProfile *GetInstance()
    {
        if (!Singleton)
            printf("assert %s failed(%d) %s\n", "0 != Singleton", 17, SOURCE_ROOT "../../src/MultiplayerManager/MpProfile.h");
        return Singleton;
    }

    char pad_0[20]; // +0x0
    int m_unk_14; // +0x14
    int m_unk_18; // +0x18
    int m_unk_1C; // +0x1C
    int m_unk_20; // +0x20
    int m_unk_24; // +0x24
    int m_unk_28; // +0x28
    int m_unk_2C; // +0x2C
    int m_unk_30; // +0x30
    int m_unk_34; // +0x34
    int m_unk_38; // +0x38
};
SIZE_IS(MpProfile, 0x3C);
AT(MpProfile, m_unk_14, 0x14);
AT(MpProfile, m_unk_28, 0x28);
AT(MpProfile, m_unk_38, 0x38);

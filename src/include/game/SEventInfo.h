#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

// size 0x28
struct SEventInfo {

    FlashEventableObject *m_weaponSwitcher; // +0x0
    int m_unk_4; // +0x4
    bool m_unk_8; // +0x8
    char pad_9[3]; // +0x9
    int m_unk_C; // +0xC
    int m_unk_10; // +0x10
    int m_unk_14; // +0x14
    int m_unk_18; // +0x18
    int m_unk_1C; // +0x1C
    int m_unk_20; // +0x20
    bool m_unk_24; // +0x24
};
SIZE_IS(SEventInfo, 0x28);
AT(SEventInfo, m_weaponSwitcher, 0x0);
AT(SEventInfo, m_unk_14, 0x14);
AT(SEventInfo, m_unk_24, 0x24);

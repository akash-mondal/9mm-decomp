#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

// size about 0x20 (never allocated alone)
struct ActiveRegion {

    int m_unk_0; // +0x0
    int m_unk_4; // +0x4
    char pad_8[8]; // +0x8
    int m_unk_10; // +0x10
    int m_unk_14; // +0x14
    char pad_18[4]; // +0x18
    int m_unk_1C; // +0x1C
};
SIZE_IS(ActiveRegion, 0x20); // estimated
AT(ActiveRegion, m_unk_0, 0x0);
AT(ActiveRegion, m_unk_10, 0x10);
AT(ActiveRegion, m_unk_1C, 0x1C);

#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

// size about 0x4 (never allocated alone)
struct AdpcmState {
    AdpcmState(); // 0x1f1a3a
    ~AdpcmState(); // 0x1f1a4c

    short m_unk_0; // +0x0
    bool m_unk_2; // +0x2
    char pad_3[1]; // +0x3
};
SIZE_IS(AdpcmState, 0x4); // estimated
AT(AdpcmState, m_unk_0, 0x0);
AT(AdpcmState, m_unk_2, 0x2);

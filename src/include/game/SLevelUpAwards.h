#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

// size about 0x10 (never allocated alone)
struct SLevelUpAwards {

    int m_unk_0; // +0x0
    int m_unk_4; // +0x4
    int m_unk_8; // +0x8
    int m_unk_C; // +0xC
};
SIZE_IS(SLevelUpAwards, 0x10); // estimated
AT(SLevelUpAwards, m_unk_0, 0x0);
AT(SLevelUpAwards, m_unk_C, 0xC);

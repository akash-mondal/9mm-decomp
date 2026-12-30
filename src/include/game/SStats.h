#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

// size about 0x8 (never allocated alone)
struct SStats {
    HEADER_INLINE void reset(glitch::io::IAttributes *); // 0x1c85e4

    int m_unk_0; // +0x0
    int m_unk_4; // +0x4
};
SIZE_IS(SStats, 0x8); // estimated
AT(SStats, m_unk_0, 0x0);
AT(SStats, m_unk_4, 0x4);

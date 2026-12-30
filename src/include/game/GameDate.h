#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

// size about 0x8 (never allocated alone)
struct GameDate {

    int m_unk_0; // +0x0
    int m_unk_4; // +0x4
};
SIZE_IS(GameDate, 0x8); // estimated
AT(GameDate, m_unk_0, 0x0);
AT(GameDate, m_unk_4, 0x4);

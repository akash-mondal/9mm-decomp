#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

// size about 0x2 (never allocated alone)
struct Mode {

    bool m_unk_0; // +0x0
    bool m_unk_1; // +0x1
};
SIZE_IS(Mode, 0x2); // estimated
AT(Mode, m_unk_0, 0x0);
AT(Mode, m_unk_1, 0x1);

#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

// size about 0x18 (never allocated alone)
struct mpc_reader_t {

    char pad_0[20]; // +0x0
    int m_unk_14; // +0x14
};
SIZE_IS(mpc_reader_t, 0x18); // estimated
AT(mpc_reader_t, m_unk_14, 0x14);

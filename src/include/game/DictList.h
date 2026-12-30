#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

// size about 0x14 (never allocated alone)
struct DictList {

    char pad_0[4]; // +0x0
    int m_unk_4; // +0x4
    char pad_8[4]; // +0x8
    int m_unk_C; // +0xC
    int m_unk_10; // +0x10
};
SIZE_IS(DictList, 0x14); // estimated
AT(DictList, m_unk_4, 0x4);
AT(DictList, m_unk_10, 0x10);

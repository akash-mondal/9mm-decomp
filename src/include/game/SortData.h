#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

// size 0x18
struct SortData {

    std::string m_unk_0; // +0x0
    int m_unk_4; // +0x4
    int m_unk_8; // +0x8
    int m_unk_C; // +0xC
    int m_unk_10; // +0x10
    int m_unk_14; // +0x14
};
SIZE_IS(SortData, 0x18);
AT(SortData, m_unk_0, 0x0);
AT(SortData, m_unk_C, 0xC);
AT(SortData, m_unk_14, 0x14);

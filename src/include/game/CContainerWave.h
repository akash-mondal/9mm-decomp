#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

// size 0x14
struct CContainerWave {
    void Load(CMemoryStream *); // 0xf72f6

    int m_unk_0; // +0x0
    int m_unk_4; // +0x4
    char pad_8[4]; // +0x8
    int m_unk_C; // +0xC
    int m_unk_10; // +0x10
};
SIZE_IS(CContainerWave, 0x14);
AT(CContainerWave, m_unk_0, 0x0);
AT(CContainerWave, m_unk_10, 0x10);

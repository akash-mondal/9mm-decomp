#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

// size 0xC
struct CContainerAmmo {
    void Load(CMemoryStream *); // 0x1ea56

    int m_unk_0; // +0x0
    int m_unk_4; // +0x4
    char pad_8[4]; // +0x8
};
SIZE_IS(CContainerAmmo, 0xC);
AT(CContainerAmmo, m_unk_0, 0x0);
AT(CContainerAmmo, m_unk_4, 0x4);

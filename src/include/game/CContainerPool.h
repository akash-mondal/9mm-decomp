#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

// size 0xC
struct CContainerPool {
    HEADER_INLINE void Load(CMemoryStream *); // 0x1e33a

    int m_unk_0; // +0x0
    int m_unk_4; // +0x4
    int m_unk_8; // +0x8
};
SIZE_IS(CContainerPool, 0xC);
AT(CContainerPool, m_unk_0, 0x0);
AT(CContainerPool, m_unk_8, 0x8);

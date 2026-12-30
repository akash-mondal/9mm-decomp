#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

// size 0xC
struct CContainerEnemy {
    HEADER_INLINE void Load(CMemoryStream *); // 0xf5ffe

    int m_unk_0; // +0x0
    int m_unk_4; // +0x4
    int m_unk_8; // +0x8
};
SIZE_IS(CContainerEnemy, 0xC);
AT(CContainerEnemy, m_unk_0, 0x0);
AT(CContainerEnemy, m_unk_8, 0x8);

#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

// size 0x8
struct CContainerItemsToDrop {
    HEADER_INLINE void Load(CMemoryStream *); // 0xa7e66

    int m_unk_0; // +0x0
    int m_unk_4; // +0x4
};
SIZE_IS(CContainerItemsToDrop, 0x8);
AT(CContainerItemsToDrop, m_unk_0, 0x0);
AT(CContainerItemsToDrop, m_unk_4, 0x4);

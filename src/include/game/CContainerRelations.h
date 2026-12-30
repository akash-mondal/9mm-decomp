#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

// size 0x8
struct CContainerRelations {
    HEADER_INLINE void Load(CMemoryStream *); // 0xe0522

    int m_unk_0; // +0x0
    int m_unk_4; // +0x4
};
SIZE_IS(CContainerRelations, 0x8);
AT(CContainerRelations, m_unk_0, 0x0);
AT(CContainerRelations, m_unk_4, 0x4);

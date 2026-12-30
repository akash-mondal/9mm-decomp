#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

// size 0x8
struct CContainerSegment {
    HEADER_INLINE void Load(CMemoryStream *); // 0xf6276

    glitch::core::stringc m_unk_0; // +0x0
    int m_unk_4; // +0x4
};
SIZE_IS(CContainerSegment, 0x8);
AT(CContainerSegment, m_unk_0, 0x0);
AT(CContainerSegment, m_unk_4, 0x4);

#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/CContainerFilterNode.h"

// size 0xC
struct CContainerFilter {
    HEADER_INLINE void Load(CMemoryStream *); // 0x85a7e

    std::vector<CContainerFilterNode> m_unk_0; // +0x0
};
SIZE_IS(CContainerFilter, 0xC);
AT(CContainerFilter, m_unk_0, 0x0);

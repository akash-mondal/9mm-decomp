#pragma once
#include "std.h"
#include "fwd.h"
#include "game/CContainerMetaZone.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/CContainerZone_.h"

// size 0x18
struct CContainerGroup {
    HEADER_INLINE CContainerGroup(); // 0x1c494
    HEADER_INLINE ~CContainerGroup() throw() HEADER_EMPTY_BODY // 0x1ce64
    HEADER_INLINE CContainerGroup(const CContainerGroup &); // 0x1f0ea
    HEADER_INLINE void Load(CMemoryStream *); // 0x1e0ee
    HEADER_INLINE CContainerGroup &operator=(const CContainerGroup &); // 0x1f020

    std::vector<CContainerZone_> m_unk_0; // +0x0
    std::vector<CContainerMetaZone> m_unk_C; // +0xC
};
SIZE_IS(CContainerGroup, 0x18);
AT(CContainerGroup, m_unk_0, 0x0);
AT(CContainerGroup, m_unk_C, 0xC);

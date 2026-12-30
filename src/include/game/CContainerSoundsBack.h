#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

// size 0x8
struct CContainerSoundsBack {
    HEADER_INLINE CContainerSoundsBack(); // 0xf5dd2
    HEADER_INLINE CContainerSoundsBack(const CContainerSoundsBack &); // 0xf7dba
    HEADER_INLINE ~CContainerSoundsBack() throw() HEADER_EMPTY_BODY // 0xf7e12
    HEADER_INLINE void Load(CMemoryStream *); // 0xf61a0
    HEADER_INLINE CContainerSoundsBack &operator=(const CContainerSoundsBack &); // 0xf68aa

    glitch::core::stringc m_unk_0; // +0x0
    glitch::core::stringc m_unk_4; // +0x4
};
SIZE_IS(CContainerSoundsBack, 0x8);
AT(CContainerSoundsBack, m_unk_0, 0x0);
AT(CContainerSoundsBack, m_unk_4, 0x4);

#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

// size 0x8
struct CContainerAnimation_ {
    HEADER_INLINE void Load(CMemoryStream *); // 0xa4e80

    glitch::core::stringc m_unk_0; // +0x0
    float m_unk_4; // +0x4
};
SIZE_IS(CContainerAnimation_, 0x8);
AT(CContainerAnimation_, m_unk_0, 0x0);
AT(CContainerAnimation_, m_unk_4, 0x4);

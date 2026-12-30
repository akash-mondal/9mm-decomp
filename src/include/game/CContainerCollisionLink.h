#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

// size 0x8
struct CContainerCollisionLink {
    HEADER_INLINE void Load(CMemoryStream *); // 0x93aec

    glitch::core::stringc m_unk_0; // +0x0
    int m_unk_4; // +0x4
};
SIZE_IS(CContainerCollisionLink, 0x8);
AT(CContainerCollisionLink, m_unk_0, 0x0);
AT(CContainerCollisionLink, m_unk_4, 0x4);

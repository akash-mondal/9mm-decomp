#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

// size 0x8
struct CContainerFilterNode {
    HEADER_INLINE void Load(CMemoryStream *); // 0x84ec4

    glitch::core::stringc m_unk_0; // +0x0
    float m_unk_4; // +0x4
};
SIZE_IS(CContainerFilterNode, 0x8);
AT(CContainerFilterNode, m_unk_0, 0x0);
AT(CContainerFilterNode, m_unk_4, 0x4);

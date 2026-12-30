#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

// size 0xC
struct CContainerAmbient {
    HEADER_INLINE void Load(CMemoryStream *); // 0x1e448

    glitch::core::stringc m_unk_0; // +0x0
    int m_unk_4; // +0x4
    int m_unk_8; // +0x8
};
SIZE_IS(CContainerAmbient, 0xC);
AT(CContainerAmbient, m_unk_0, 0x0);
AT(CContainerAmbient, m_unk_8, 0x8);

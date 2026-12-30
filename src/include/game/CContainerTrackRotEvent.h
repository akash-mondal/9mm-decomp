#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

// size 0x18
struct CContainerTrackRotEvent {
    HEADER_INLINE void Load(CMemoryStream *); // 0x8ae9a

    glitch::core::stringc m_unk_0; // +0x0
    float m_unk_4; // +0x4
    float m_unk_8; // +0x8
    float m_unk_C; // +0xC
    int m_unk_10; // +0x10
    int m_unk_14; // +0x14
};
SIZE_IS(CContainerTrackRotEvent, 0x18);
AT(CContainerTrackRotEvent, m_unk_0, 0x0);
AT(CContainerTrackRotEvent, m_unk_C, 0xC);
AT(CContainerTrackRotEvent, m_unk_14, 0x14);

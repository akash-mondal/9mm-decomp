#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

// size 0x14
struct CContainerTrackAnimatedEvent {
    HEADER_INLINE void Load(CMemoryStream *); // 0x8af7a

    glitch::core::stringc m_unk_0; // +0x0
    int m_unk_4; // +0x4
    float m_unk_8; // +0x8
    int m_unk_C; // +0xC
    int m_unk_10; // +0x10
};
SIZE_IS(CContainerTrackAnimatedEvent, 0x14);
AT(CContainerTrackAnimatedEvent, m_unk_0, 0x0);
AT(CContainerTrackAnimatedEvent, m_unk_8, 0x8);
AT(CContainerTrackAnimatedEvent, m_unk_10, 0x10);

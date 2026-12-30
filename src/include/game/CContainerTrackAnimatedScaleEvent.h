#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

// size 0x14
struct CContainerTrackAnimatedScaleEvent {
    HEADER_INLINE void Load(CMemoryStream *); // 0x8aa9a

    float m_unk_0; // +0x0
    float m_unk_4; // +0x4
    float m_unk_8; // +0x8
    int m_unk_C; // +0xC
    int m_unk_10; // +0x10
};
SIZE_IS(CContainerTrackAnimatedScaleEvent, 0x14);
AT(CContainerTrackAnimatedScaleEvent, m_unk_0, 0x0);
AT(CContainerTrackAnimatedScaleEvent, m_unk_8, 0x8);
AT(CContainerTrackAnimatedScaleEvent, m_unk_10, 0x10);

#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

// size 0x14
struct CContainerTrackPosEvent {
    HEADER_INLINE void Load(CMemoryStream *); // 0x8aae6

    float m_unk_0; // +0x0
    float m_unk_4; // +0x4
    float m_unk_8; // +0x8
    int m_unk_C; // +0xC
    int m_unk_10; // +0x10
};
SIZE_IS(CContainerTrackPosEvent, 0x14);
AT(CContainerTrackPosEvent, m_unk_0, 0x0);
AT(CContainerTrackPosEvent, m_unk_8, 0x8);
AT(CContainerTrackPosEvent, m_unk_10, 0x10);

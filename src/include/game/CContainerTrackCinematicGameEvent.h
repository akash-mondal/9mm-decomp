#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

// size 0x10
struct CContainerTrackCinematicGameEvent {
    HEADER_INLINE void Load(CMemoryStream *); // 0x8a9cc

    int m_unk_0; // +0x0
    int m_unk_4; // +0x4
    int m_unk_8; // +0x8
    int m_unk_C; // +0xC
};
SIZE_IS(CContainerTrackCinematicGameEvent, 0x10);
AT(CContainerTrackCinematicGameEvent, m_unk_0, 0x0);
AT(CContainerTrackCinematicGameEvent, m_unk_C, 0xC);

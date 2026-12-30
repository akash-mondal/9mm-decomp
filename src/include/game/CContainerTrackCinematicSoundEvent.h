#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

// size 0x10
struct CContainerTrackCinematicSoundEvent {
    HEADER_INLINE void Load(CMemoryStream *); // 0x8af2e

    int m_unk_0; // +0x0
    int m_unk_4; // +0x4
    glitch::core::stringc m_unk_8; // +0x8
    bool m_unk_C; // +0xC
};
SIZE_IS(CContainerTrackCinematicSoundEvent, 0x10);
AT(CContainerTrackCinematicSoundEvent, m_unk_0, 0x0);
AT(CContainerTrackCinematicSoundEvent, m_unk_C, 0xC);

#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

// size 0xC
struct CContainerTrackCinematicScriptEvent {
    HEADER_INLINE void Load(CMemoryStream *); // 0x8aef2

    int m_unk_0; // +0x0
    int m_unk_4; // +0x4
    glitch::core::stringc m_unk_8; // +0x8
};
SIZE_IS(CContainerTrackCinematicScriptEvent, 0xC);
AT(CContainerTrackCinematicScriptEvent, m_unk_0, 0x0);
AT(CContainerTrackCinematicScriptEvent, m_unk_8, 0x8);

#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/CContainerTrackCinematicScriptEvent.h"

// size 0xC
struct CContainerTrackCinematicScript {
    HEADER_INLINE void Load(CMemoryStream *); // 0x8ef5a

    std::vector<CContainerTrackCinematicScriptEvent> m_unk_0; // +0x0
};
SIZE_IS(CContainerTrackCinematicScript, 0xC);
AT(CContainerTrackCinematicScript, m_unk_0, 0x0);

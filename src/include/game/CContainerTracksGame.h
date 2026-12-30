#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/CContainerTrackCinematicGameEvent.h"

// size 0x10
struct CContainerTracksGame {
    HEADER_INLINE void Load(CMemoryStream *); // 0x8aa12

    int m_unk_0; // +0x0
    std::vector<CContainerTrackCinematicGameEvent> m_unk_4; // +0x4
};
SIZE_IS(CContainerTracksGame, 0x10);
AT(CContainerTracksGame, m_unk_0, 0x0);
AT(CContainerTracksGame, m_unk_4, 0x4);

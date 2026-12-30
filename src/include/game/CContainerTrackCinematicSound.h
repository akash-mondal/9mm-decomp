#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/CContainerTrackCinematicSoundEvent.h"

// size 0xC
struct CContainerTrackCinematicSound {
    HEADER_INLINE void Load(CMemoryStream *); // 0x92068

    std::vector<CContainerTrackCinematicSoundEvent> m_unk_0; // +0x0
};
SIZE_IS(CContainerTrackCinematicSound, 0xC);
AT(CContainerTrackCinematicSound, m_unk_0, 0x0);

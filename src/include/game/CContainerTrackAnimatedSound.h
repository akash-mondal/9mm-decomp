#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/CContainerTrackAnimatedSoundEvent.h"

// size 0xC
struct CContainerTrackAnimatedSound {
    HEADER_INLINE void Load(CMemoryStream *); // 0x8ddfa

    std::vector<CContainerTrackAnimatedSoundEvent> m_unk_0; // +0x0
};
SIZE_IS(CContainerTrackAnimatedSound, 0xC);
AT(CContainerTrackAnimatedSound, m_unk_0, 0x0);

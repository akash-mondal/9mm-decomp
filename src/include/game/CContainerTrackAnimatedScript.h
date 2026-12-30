#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/CContainerTrackAnimatedScriptEvent.h"

// size 0xC
struct CContainerTrackAnimatedScript {
    HEADER_INLINE void Load(CMemoryStream *); // 0x918da

    std::vector<CContainerTrackAnimatedScriptEvent> m_unk_0; // +0x0
};
SIZE_IS(CContainerTrackAnimatedScript, 0xC);
AT(CContainerTrackAnimatedScript, m_unk_0, 0x0);

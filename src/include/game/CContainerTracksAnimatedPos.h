#pragma once
#include "std.h"
#include "fwd.h"
#include "game/CContainerTrackPosEvent.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

// size 0x10
struct CContainerTracksAnimatedPos {
    HEADER_INLINE CContainerTracksAnimatedPos(); // 0x89716
    HEADER_INLINE CContainerTracksAnimatedPos(const CContainerTracksAnimatedPos &); // 0x8cc98
    HEADER_INLINE ~CContainerTracksAnimatedPos() throw() HEADER_EMPTY_BODY // 0x8ccf0
    HEADER_INLINE CContainerTracksAnimatedPos &operator=(const CContainerTracksAnimatedPos &); // 0x8bec2
    HEADER_INLINE void Load(CMemoryStream *); // 0x8c18e

    glitch::core::stringc m_unk_0; // +0x0
    std::vector<CContainerTrackPosEvent> m_unk_4; // +0x4
};
SIZE_IS(CContainerTracksAnimatedPos, 0x10);
AT(CContainerTracksAnimatedPos, m_unk_0, 0x0);
AT(CContainerTracksAnimatedPos, m_unk_4, 0x4);

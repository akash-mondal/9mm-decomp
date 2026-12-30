#pragma once
#include "std.h"
#include "fwd.h"
#include "game/CContainerTrackAnimatedScaleEvent.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

// size 0x10
struct CContainerTracksAnimatedScale : glitch::core::stringc,
                                        std::vector<CContainerTrackAnimatedScaleEvent> {
    HEADER_INLINE CContainerTracksAnimatedScale(); // 0x89766
    HEADER_INLINE CContainerTracksAnimatedScale(const CContainerTracksAnimatedScale &); // 0x8e1c0
    HEADER_INLINE ~CContainerTracksAnimatedScale() throw() HEADER_EMPTY_BODY // 0x8e218
    HEADER_INLINE CContainerTracksAnimatedScale &operator=(const CContainerTracksAnimatedScale &); // 0x8c33e
    HEADER_INLINE void Load(CMemoryStream *); // 0x8c60a

};
SIZE_IS(CContainerTracksAnimatedScale, 0x10);

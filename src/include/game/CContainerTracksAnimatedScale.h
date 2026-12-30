#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

// size 0x10
struct CContainerTracksAnimatedScale : glitch::core::stringc,
                                        std::vector<CContainerTrackAnimatedScaleEvent> {
    CContainerTracksAnimatedScale(); // 0x89766
    CContainerTracksAnimatedScale(const CContainerTracksAnimatedScale &); // 0x8e1c0
    ~CContainerTracksAnimatedScale() throw(); // 0x8e218
    CContainerTracksAnimatedScale &operator=(const CContainerTracksAnimatedScale &); // 0x8c33e
    void Load(CMemoryStream *); // 0x8c60a

};
SIZE_IS(CContainerTracksAnimatedScale, 0x10);

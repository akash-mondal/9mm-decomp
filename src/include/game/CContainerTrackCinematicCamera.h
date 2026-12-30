#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/CContainerTrackCinematicCameraEvent.h"

// size 0x10
struct CContainerTrackCinematicCamera : glitch::core::stringc,
                                        std::vector<CContainerTrackCinematicCameraEvent> {
    HEADER_INLINE CContainerTrackCinematicCamera(); // 0x8978e
    HEADER_INLINE CContainerTrackCinematicCamera(const CContainerTrackCinematicCamera &); // 0x8de94
    HEADER_INLINE CContainerTrackCinematicCamera &operator=(const CContainerTrackCinematicCamera &); // 0x8ba7e
    HEADER_INLINE void Load(CMemoryStream *); // 0x8bd2a

};
SIZE_IS(CContainerTrackCinematicCamera, 0x10);

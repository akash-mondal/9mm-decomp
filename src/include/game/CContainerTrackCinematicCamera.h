#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

// size 0x10
struct CContainerTrackCinematicCamera : glitch::core::stringc,
                                        std::vector<CContainerTrackCinematicCameraEvent> {
    CContainerTrackCinematicCamera(); // 0x8978e
    CContainerTrackCinematicCamera(const CContainerTrackCinematicCamera &); // 0x8de94
    ~CContainerTrackCinematicCamera(); // 0x8deec
    CContainerTrackCinematicCamera &operator=(const CContainerTrackCinematicCamera &); // 0x8ba7e
    void Load(CMemoryStream *); // 0x8bd2a

};
SIZE_IS(CContainerTrackCinematicCamera, 0x10);

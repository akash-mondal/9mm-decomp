#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

// size 0x10
struct CContainerTrackCinematicCamera {
    CContainerTrackCinematicCamera(); // 0x8978e
    CContainerTrackCinematicCamera(const CContainerTrackCinematicCamera &); // 0x8de94
    ~CContainerTrackCinematicCamera(); // 0x8deec
    CContainerTrackCinematicCamera &operator=(const CContainerTrackCinematicCamera &); // 0x8ba7e
    void Load(CMemoryStream *); // 0x8bd2a

    glitch::core::stringc m_unk_0; // +0x0
    std::vector<CContainerTrackCinematicCameraEvent> m_unk_4; // +0x4
};
SIZE_IS(CContainerTrackCinematicCamera, 0x10);
AT(CContainerTrackCinematicCamera, m_unk_0, 0x0);
AT(CContainerTrackCinematicCamera, m_unk_4, 0x4);

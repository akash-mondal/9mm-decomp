#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

// size 0xC
struct CContainerTrackCinematicSound {
    void Load(CMemoryStream *); // 0x92068

    int m_unk_0; // +0x0
    int m_unk_4; // +0x4
    char pad_8[4]; // +0x8
};
SIZE_IS(CContainerTrackCinematicSound, 0xC);
AT(CContainerTrackCinematicSound, m_unk_0, 0x0);
AT(CContainerTrackCinematicSound, m_unk_4, 0x4);

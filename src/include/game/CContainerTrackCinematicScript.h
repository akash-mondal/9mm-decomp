#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

// size 0xC
struct CContainerTrackCinematicScript {
    void Load(CMemoryStream *); // 0x8ef5a

    int m_unk_0; // +0x0
    int m_unk_4; // +0x4
    char pad_8[4]; // +0x8
};
SIZE_IS(CContainerTrackCinematicScript, 0xC);
AT(CContainerTrackCinematicScript, m_unk_0, 0x0);
AT(CContainerTrackCinematicScript, m_unk_4, 0x4);

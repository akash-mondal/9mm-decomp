#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

// size 0x20
struct CContainerTrackCinematicCameraEvent {
    HEADER_INLINE void Load(CMemoryStream *); // 0x8ab32

    int m_unk_0; // +0x0
    int m_unk_4; // +0x4
    float m_unk_8; // +0x8
    float m_unk_C; // +0xC
    float m_unk_10; // +0x10
    float m_unk_14; // +0x14
    float m_unk_18; // +0x18
    float m_unk_1C; // +0x1C
};
SIZE_IS(CContainerTrackCinematicCameraEvent, 0x20);
AT(CContainerTrackCinematicCameraEvent, m_unk_0, 0x0);
AT(CContainerTrackCinematicCameraEvent, m_unk_10, 0x10);
AT(CContainerTrackCinematicCameraEvent, m_unk_1C, 0x1C);

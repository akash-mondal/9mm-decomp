#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/core/vector3d.h"

// size 0x20
struct CContainerTrackCinematicCameraEvent {
    FORCE_INLINE CContainerTrackCinematicCameraEvent() : m_unk_8(0.0f, 0.0f, 0.0f), m_unk_14(0.0f, 0.0f, 0.0f) {} // the rest stays unset
    HEADER_INLINE void Load(CMemoryStream *); // 0x8ab32

    int m_unk_0; // +0x0
    int m_unk_4; // +0x4
    glitch::core::vector3df m_unk_8; // +0x8
    glitch::core::vector3df m_unk_14; // +0x14
};
SIZE_IS(CContainerTrackCinematicCameraEvent, 0x20);
AT(CContainerTrackCinematicCameraEvent, m_unk_0, 0x0);

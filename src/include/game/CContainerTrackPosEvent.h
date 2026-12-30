#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/core/vector3d.h"

// size 0x14
struct CContainerTrackPosEvent {
    FORCE_INLINE CContainerTrackPosEvent() : m_unk_0(0.0f, 0.0f, 0.0f) {} // the rest stays unset
    HEADER_INLINE void Load(CMemoryStream *); // 0x8aae6

    glitch::core::vector3df m_unk_0; // +0x0
    int m_unk_C; // +0xC
    int m_unk_10; // +0x10
};
SIZE_IS(CContainerTrackPosEvent, 0x14);
AT(CContainerTrackPosEvent, m_unk_0, 0x0);
AT(CContainerTrackPosEvent, m_unk_10, 0x10);

#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/core/vector3d.h"

// size 0x14
struct CContainerTrackAnimatedScaleEvent {
    FORCE_INLINE CContainerTrackAnimatedScaleEvent() : m_unk_0(0.0f, 0.0f, 0.0f) {} // the rest stays unset
    HEADER_INLINE void Load(CMemoryStream *); // 0x8aa9a

    glitch::core::vector3df m_unk_0; // +0x0
    int m_unk_C; // +0xC
    int m_unk_10; // +0x10
};
SIZE_IS(CContainerTrackAnimatedScaleEvent, 0x14);
AT(CContainerTrackAnimatedScaleEvent, m_unk_0, 0x0);
AT(CContainerTrackAnimatedScaleEvent, m_unk_10, 0x10);

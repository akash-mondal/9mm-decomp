#pragma once
#include "std.h"
#include "fwd.h"
#include "game/CContainerTrackRotEvent.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

// size 0x10
struct CContainerTracksAnimatedRot {
    HEADER_INLINE CContainerTracksAnimatedRot(); // 0x8973e
    HEADER_INLINE ~CContainerTracksAnimatedRot() throw() HEADER_EMPTY_BODY // 0x8cc36
    HEADER_INLINE CContainerTracksAnimatedRot(const CContainerTracksAnimatedRot &); // 0x8fef8
    HEADER_INLINE void Load(CMemoryStream *); // 0x8fbda
    HEADER_INLINE CContainerTracksAnimatedRot &operator=(const CContainerTracksAnimatedRot &); // 0x9043c

    glitch::core::stringc m_unk_0; // +0x0
    std::vector<CContainerTrackRotEvent> m_unk_4; // +0x4
};
SIZE_IS(CContainerTracksAnimatedRot, 0x10);
AT(CContainerTracksAnimatedRot, m_unk_0, 0x0);
AT(CContainerTracksAnimatedRot, m_unk_4, 0x4);

#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

// size 0x10
struct CContainerTracksAnimatedRot {
    CContainerTracksAnimatedRot(); // 0x8973e
    ~CContainerTracksAnimatedRot() throw(); // 0x8cc36
    CContainerTracksAnimatedRot(const CContainerTracksAnimatedRot &); // 0x8fef8
    void Load(CMemoryStream *); // 0x8fbda
    CContainerTracksAnimatedRot &operator=(const CContainerTracksAnimatedRot &); // 0x9043c

    glitch::core::stringc m_unk_0; // +0x0
    std::vector<CContainerTrackRotEvent> m_unk_4; // +0x4
};
SIZE_IS(CContainerTracksAnimatedRot, 0x10);
AT(CContainerTracksAnimatedRot, m_unk_0, 0x0);
AT(CContainerTracksAnimatedRot, m_unk_4, 0x4);

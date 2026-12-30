#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

// size 0x10
struct CContainerTracksAnimatedPos {
    CContainerTracksAnimatedPos(); // 0x89716
    CContainerTracksAnimatedPos(const CContainerTracksAnimatedPos &); // 0x8cc98
    ~CContainerTracksAnimatedPos() throw(); // 0x8ccf0
    CContainerTracksAnimatedPos &operator=(const CContainerTracksAnimatedPos &); // 0x8bec2
    void Load(CMemoryStream *); // 0x8c18e

    glitch::core::stringc m_unk_0; // +0x0
    std::vector<CContainerTrackPosEvent> m_unk_4; // +0x4
};
SIZE_IS(CContainerTracksAnimatedPos, 0x10);
AT(CContainerTracksAnimatedPos, m_unk_0, 0x0);
AT(CContainerTracksAnimatedPos, m_unk_4, 0x4);

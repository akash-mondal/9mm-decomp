#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

// size 0x10
struct CContainerTracksAnimatedScale {
    CContainerTracksAnimatedScale(); // 0x89766
    CContainerTracksAnimatedScale(const CContainerTracksAnimatedScale &); // 0x8e1c0
    ~CContainerTracksAnimatedScale(); // 0x8e218
    CContainerTracksAnimatedScale &operator=(const CContainerTracksAnimatedScale &); // 0x8c33e
    void Load(CMemoryStream *); // 0x8c60a

    glitch::core::stringc m_unk_0; // +0x0
    std::vector<CContainerTrackAnimatedScaleEvent> m_unk_4; // +0x4
};
SIZE_IS(CContainerTracksAnimatedScale, 0x10);
AT(CContainerTracksAnimatedScale, m_unk_0, 0x0);
AT(CContainerTracksAnimatedScale, m_unk_4, 0x4);

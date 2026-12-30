#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/CContainerSurfaceSoundList.h"

// size 0x10
struct CContainerSoundsForSurfaces {
    HEADER_INLINE void Load(CMemoryStream *); // 0x9d456

    int m_unk_0; // +0x0
    std::vector<CContainerSurfaceSoundList> m_unk_4; // +0x4
};
SIZE_IS(CContainerSoundsForSurfaces, 0x10);
AT(CContainerSoundsForSurfaces, m_unk_0, 0x0);
AT(CContainerSoundsForSurfaces, m_unk_4, 0x4);

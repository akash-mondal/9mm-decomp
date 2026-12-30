#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/CContainerBulletCategory.h"

// size 0xC
struct CContainerAmmo {
    HEADER_INLINE void Load(CMemoryStream *); // 0x1ea56

    std::vector<CContainerBulletCategory> m_unk_0; // +0x0
};
SIZE_IS(CContainerAmmo, 0xC);
AT(CContainerAmmo, m_unk_0, 0x0);

#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

// size 0x8
struct CContainerSecondaryWeapon {
    HEADER_INLINE void Load(CMemoryStream *); // 0x1e194

    int m_unk_0; // +0x0
    int m_unk_4; // +0x4
};
SIZE_IS(CContainerSecondaryWeapon, 0x8);
AT(CContainerSecondaryWeapon, m_unk_0, 0x0);
AT(CContainerSecondaryWeapon, m_unk_4, 0x4);

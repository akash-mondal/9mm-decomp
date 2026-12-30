#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

// size 0x8
struct CContainerPrimaryWeapon {
    HEADER_INLINE void Load(CMemoryStream *); // 0x1e1c4

    int m_unk_0; // +0x0
    int m_unk_4; // +0x4
};
SIZE_IS(CContainerPrimaryWeapon, 0x8);
AT(CContainerPrimaryWeapon, m_unk_0, 0x0);
AT(CContainerPrimaryWeapon, m_unk_4, 0x4);

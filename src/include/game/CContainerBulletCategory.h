#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

// size 0x8
struct CContainerBulletCategory {
    HEADER_INLINE void Load(CMemoryStream *); // 0x1e2a8

    int m_unk_0; // +0x0
    int m_unk_4; // +0x4
};
SIZE_IS(CContainerBulletCategory, 0x8);
AT(CContainerBulletCategory, m_unk_0, 0x0);
AT(CContainerBulletCategory, m_unk_4, 0x4);

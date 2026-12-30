#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/CContainerEnemy.h"

// size 0x14
struct CContainerWave {
    HEADER_INLINE void Load(CMemoryStream *); // 0xf72f6

    std::vector<CContainerEnemy> m_unk_0; // +0x0
    int m_unk_C; // +0xC
    int m_unk_10; // +0x10
};
SIZE_IS(CContainerWave, 0x14);
AT(CContainerWave, m_unk_0, 0x0);
AT(CContainerWave, m_unk_10, 0x10);

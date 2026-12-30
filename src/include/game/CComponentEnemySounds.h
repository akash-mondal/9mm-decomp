#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/IComponentBase.h"

// size 0xC
struct CComponentEnemySounds : IComponentBase {
    HEADER_INLINE virtual ~CComponentEnemySounds() HEADER_EMPTY_BODY // slot +0x00 0xf6ede

    HEADER_INLINE void Load(CMemoryStream *); // 0xf6746

    int m_unk_4; // +0x4
    bool m_unk_8; // +0x8
};
SIZE_IS(CComponentEnemySounds, 0xC);
AT(CComponentEnemySounds, m_unk_4, 0x4);
AT(CComponentEnemySounds, m_unk_8, 0x8);

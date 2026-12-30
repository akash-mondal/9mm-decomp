#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/IComponentBase.h"

// size 0x8
struct CComponentMeleeCombat : IComponentBase {
    HEADER_INLINE virtual ~CComponentMeleeCombat() HEADER_EMPTY_BODY // slot +0x00 0xf6e54

    HEADER_INLINE void Load(CMemoryStream *); // 0xf66dc

    bool m_unk_4; // +0x4
    bool m_unk_5; // +0x5
};
SIZE_IS(CComponentMeleeCombat, 0x8);
AT(CComponentMeleeCombat, m_unk_4, 0x4);
AT(CComponentMeleeCombat, m_unk_5, 0x5);

#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/IComponentBase.h"

// size 0xC
struct CComponentJumpZone : IComponentBase {
    HEADER_INLINE virtual ~CComponentJumpZone() HEADER_EMPTY_BODY // slot +0x00 0xf6e82

    HEADER_INLINE void Load(CMemoryStream *); // 0xf6712

    bool m_unk_4; // +0x4
    int m_unk_8; // +0x8
};
SIZE_IS(CComponentJumpZone, 0xC);
AT(CComponentJumpZone, m_unk_4, 0x4);
AT(CComponentJumpZone, m_unk_8, 0x8);

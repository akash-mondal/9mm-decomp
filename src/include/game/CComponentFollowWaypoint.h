#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/IComponentBase.h"

// size 0xC
struct CComponentFollowWaypoint : IComponentBase {
    HEADER_INLINE virtual ~CComponentFollowWaypoint() HEADER_EMPTY_BODY // slot +0x00 0x9c49a

    HEADER_INLINE void Load(CMemoryStream *); // 0x9c4ae

    int m_unk_4; // +0x4
    int m_unk_8; // +0x8
};
SIZE_IS(CComponentFollowWaypoint, 0xC);
AT(CComponentFollowWaypoint, m_unk_4, 0x4);
AT(CComponentFollowWaypoint, m_unk_8, 0x8);

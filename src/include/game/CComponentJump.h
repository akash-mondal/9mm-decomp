#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/IComponentBase.h"
#include "game/CContainerJump.h"

// size 0x10
struct CComponentJump : IComponentBase {
    HEADER_INLINE virtual ~CComponentJump() HEADER_EMPTY_BODY // slot +0x00 0xa8828

    HEADER_INLINE void Load(CMemoryStream *); // 0xa8b72

    std::vector<CContainerJump> m_unk_4; // +0x4
};
SIZE_IS(CComponentJump, 0x10);
AT(CComponentJump, m_unk_4, 0x4);

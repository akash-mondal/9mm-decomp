#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/IComponentBase.h"
#include "game/CContainerPool.h"

// size 0x10
struct CComponentLevelPool : IComponentBase {
    HEADER_INLINE virtual ~CComponentLevelPool() HEADER_EMPTY_BODY // slot +0x00 0x1ccfa

    HEADER_INLINE void Load(CMemoryStream *); // 0x1e374

    std::vector<CContainerPool> m_unk_4; // +0x4
};
SIZE_IS(CComponentLevelPool, 0x10);
AT(CComponentLevelPool, m_unk_4, 0x4);

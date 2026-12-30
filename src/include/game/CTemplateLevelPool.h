#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/CComponentLevelPool.h"

// size about 0x18 (never allocated alone)
struct CTemplateLevelPool : CComponentLevelPool {
    HEADER_INLINE virtual ~CTemplateLevelPool() HEADER_EMPTY_BODY // slot +0x00 0x1cd42

    HEADER_INLINE void Load(CMemoryStream *); // 0x1e484

    int m_unk_10; // +0x10
    bool m_unk_14; // +0x14
    char pad_15[3]; // +0x15
};
SIZE_IS(CTemplateLevelPool, 0x18); // estimated
AT(CTemplateLevelPool, m_unk_10, 0x10);
AT(CTemplateLevelPool, m_unk_14, 0x14);

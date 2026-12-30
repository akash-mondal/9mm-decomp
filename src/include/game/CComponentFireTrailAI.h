#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/IComponentBase.h"

// size 0x10
struct CComponentFireTrailAI : IComponentBase {
    HEADER_INLINE virtual ~CComponentFireTrailAI() HEADER_EMPTY_BODY // slot +0x00 0xf6eb0

    HEADER_INLINE void Load(CMemoryStream *); // 0xf609a

    float m_unk_4; // +0x4
    int m_unk_8; // +0x8
    int m_unk_C; // +0xC
};
SIZE_IS(CComponentFireTrailAI, 0x10);
AT(CComponentFireTrailAI, m_unk_4, 0x4);
AT(CComponentFireTrailAI, m_unk_C, 0xC);

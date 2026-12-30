#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/IComponentBase.h"

// size 0x10
struct CComponentSpotTrigger : IComponentBase {
    HEADER_INLINE virtual ~CComponentSpotTrigger() HEADER_EMPTY_BODY // slot +0x00 0xdb61e

    HEADER_INLINE void Load(CMemoryStream *); // 0xdb652

    int m_unk_4; // +0x4
    int m_unk_8; // +0x8
    glitch::core::stringc m_unk_C; // +0xC
};
SIZE_IS(CComponentSpotTrigger, 0x10);
AT(CComponentSpotTrigger, m_unk_4, 0x4);
AT(CComponentSpotTrigger, m_unk_C, 0xC);

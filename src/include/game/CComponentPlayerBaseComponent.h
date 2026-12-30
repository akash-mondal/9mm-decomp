#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/IComponentBase.h"

// size 0xC
struct CComponentPlayerBaseComponent : IComponentBase {
    HEADER_INLINE virtual ~CComponentPlayerBaseComponent() HEADER_EMPTY_BODY // slot +0x00 0xc10e4

    HEADER_INLINE void Load(CMemoryStream *); // 0xc10f8

    float m_unk_4; // +0x4
    float m_unk_8; // +0x8
};
SIZE_IS(CComponentPlayerBaseComponent, 0xC);
AT(CComponentPlayerBaseComponent, m_unk_4, 0x4);
AT(CComponentPlayerBaseComponent, m_unk_8, 0x8);

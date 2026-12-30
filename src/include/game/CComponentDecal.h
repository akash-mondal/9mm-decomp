#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/IComponentBase.h"

// size 0x18
struct CComponentDecal : IComponentBase {
    HEADER_INLINE virtual ~CComponentDecal() HEADER_EMPTY_BODY // slot +0x00 0x970ae

    HEADER_INLINE void Load(CMemoryStream *); // 0x970c2

    float m_unk_4; // +0x4
    float m_unk_8; // +0x8
    float m_unk_C; // +0xC
    int m_unk_10; // +0x10
    int m_unk_14; // +0x14
};
SIZE_IS(CComponentDecal, 0x18);
AT(CComponentDecal, m_unk_4, 0x4);
AT(CComponentDecal, m_unk_C, 0xC);
AT(CComponentDecal, m_unk_14, 0x14);

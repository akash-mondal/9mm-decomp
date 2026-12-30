#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/IComponentBase.h"

// size 0x28
struct CComponentAwareness : IComponentBase {
    HEADER_INLINE virtual ~CComponentAwareness() HEADER_EMPTY_BODY // slot +0x00 0x87438

    HEADER_INLINE void Load(CMemoryStream *); // 0x8744c

    float m_unk_4; // +0x4
    float m_unk_8; // +0x8
    float m_unk_C; // +0xC
    float m_unk_10; // +0x10
    float m_unk_14; // +0x14
    float m_unk_18; // +0x18
    float m_unk_1C; // +0x1C
    float m_unk_20; // +0x20
    float m_unk_24; // +0x24
};
SIZE_IS(CComponentAwareness, 0x28);
AT(CComponentAwareness, m_unk_4, 0x4);
AT(CComponentAwareness, m_unk_14, 0x14);
AT(CComponentAwareness, m_unk_24, 0x24);

#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/IComponentBase.h"

// size 0x24
struct CComponentInteractive : IComponentBase {
    HEADER_INLINE virtual ~CComponentInteractive() HEADER_EMPTY_BODY // slot +0x00 0xa79fc

    HEADER_INLINE CComponentInteractive(); // 0xa7964
    HEADER_INLINE void Load(CMemoryStream *); // 0xa7986

    bool m_unk_4; // +0x4
    float m_unk_8; // +0x8
    float m_unk_C; // +0xC
    float m_unk_10; // +0x10
    float m_unk_14; // +0x14
    glitch::core::stringc m_unk_18; // +0x18
    int m_unk_1C; // +0x1C
    glitch::core::stringc m_unk_20; // +0x20
};
SIZE_IS(CComponentInteractive, 0x24);
AT(CComponentInteractive, m_unk_4, 0x4);
AT(CComponentInteractive, m_unk_14, 0x14);
AT(CComponentInteractive, m_unk_20, 0x20);

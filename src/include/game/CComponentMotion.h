#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/IComponentBase.h"

// size 0x40
struct CComponentMotion : IComponentBase {
    HEADER_INLINE virtual ~CComponentMotion() HEADER_EMPTY_BODY // slot +0x00 0xb1788

    HEADER_INLINE CComponentMotion() throw(); // 0xb14a8
    HEADER_INLINE void Load(CMemoryStream *); // 0xb16ae

    glitch::core::stringc m_unk_4; // +0x4
    glitch::core::stringc m_unk_8; // +0x8
    float m_unk_C; // +0xC
    glitch::core::stringc m_unk_10; // +0x10
    float m_unk_14; // +0x14
    glitch::core::stringc m_unk_18; // +0x18
    float m_unk_1C; // +0x1C
    glitch::core::stringc m_unk_20; // +0x20
    float m_unk_24; // +0x24
    glitch::core::stringc m_unk_28; // +0x28
    float m_unk_2C; // +0x2C
    glitch::core::stringc m_unk_30; // +0x30
    float m_unk_34; // +0x34
    glitch::core::stringc m_unk_38; // +0x38
    float m_unk_3C; // +0x3C
};
SIZE_IS(CComponentMotion, 0x40);
AT(CComponentMotion, m_unk_4, 0x4);
AT(CComponentMotion, m_unk_20, 0x20);
AT(CComponentMotion, m_unk_3C, 0x3C);

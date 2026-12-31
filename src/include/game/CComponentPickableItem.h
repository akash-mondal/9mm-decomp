#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/IComponentBase.h"

// size 0x38
struct CComponentPickableItem : IComponentBase {
    HEADER_INLINE virtual ~CComponentPickableItem() HEADER_EMPTY_BODY // slot +0x00 0xb6dd6

    HEADER_INLINE __attribute__((nothrow)) CComponentPickableItem(); // 0xb6cf6
    HEADER_INLINE void Load(CMemoryStream *); // 0xb6d20

    int m_unk_4; // +0x4
    int m_unk_8; // +0x8
    int m_unk_C; // +0xC
    int m_unk_10; // +0x10
    int m_unk_14; // +0x14
    glitch::core::stringc m_unk_18; // +0x18
    glitch::core::stringc m_unk_1C; // +0x1C
    int m_unk_20; // +0x20
    int m_unk_24; // +0x24
    float m_unk_28; // +0x28
    glitch::core::stringc m_unk_2C; // +0x2C
    glitch::core::stringc m_unk_30; // +0x30
    glitch::core::stringc m_unk_34; // +0x34
};
SIZE_IS(CComponentPickableItem, 0x38);
AT(CComponentPickableItem, m_unk_4, 0x4);
AT(CComponentPickableItem, m_unk_1C, 0x1C);
AT(CComponentPickableItem, m_unk_34, 0x34);

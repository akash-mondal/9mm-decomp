#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/IComponentBase.h"

// size 0x30
struct CComponentTrigger : IComponentBase {
    HEADER_INLINE virtual ~CComponentTrigger() HEADER_EMPTY_BODY // slot +0x00 0xe686e

    HEADER_INLINE CComponentTrigger(); // 0xe660c
    HEADER_INLINE void Load(CMemoryStream *); // 0xe6678

    int m_unk_4; // +0x4
    float m_unk_8; // +0x8
    float m_unk_C; // +0xC
    float m_unk_10; // +0x10
    float m_unk_14; // +0x14
    float m_unk_18; // +0x18
    float m_unk_1C; // +0x1C
    int m_unk_20; // +0x20
    bool m_unk_24; // +0x24
    glitch::core::stringc m_unk_28; // +0x28
    int m_unk_2C; // +0x2C
};
SIZE_IS(CComponentTrigger, 0x30);
AT(CComponentTrigger, m_unk_4, 0x4);
AT(CComponentTrigger, m_unk_18, 0x18);
AT(CComponentTrigger, m_unk_2C, 0x2C);

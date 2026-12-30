#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/IComponentBase.h"
#include "game/CContainerFilter.h"

// size 0x24
struct CComponentAnimated : IComponentBase {
    HEADER_INLINE virtual ~CComponentAnimated() HEADER_EMPTY_BODY // slot +0x00 0x853c0

    HEADER_INLINE CComponentAnimated(); // 0x8499a
    HEADER_INLINE void Load(CMemoryStream *); // 0x85b42

    glitch::core::stringc m_unk_4; // +0x4
    glitch::core::stringc m_unk_8; // +0x8
    float m_unk_C; // +0xC
    bool m_unk_10; // +0x10
    bool m_unk_11; // +0x11
    bool m_unk_12; // +0x12
    std::vector<CContainerFilter> m_unk_14; // +0x14
    bool m_unk_20; // +0x20
    bool m_unk_21; // +0x21
    bool m_unk_22; // +0x22
};
SIZE_IS(CComponentAnimated, 0x24);
AT(CComponentAnimated, m_unk_4, 0x4);
AT(CComponentAnimated, m_unk_12, 0x12);
AT(CComponentAnimated, m_unk_22, 0x22);

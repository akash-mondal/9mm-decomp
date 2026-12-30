#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/IComponentBase.h"
#include "game/CContainerSegment.h"

// size 0x24
struct CComponentHighway : IComponentBase {
    HEADER_INLINE virtual ~CComponentHighway() HEADER_EMPTY_BODY // slot +0x00 0xf8b20

    HEADER_INLINE CComponentHighway(); // 0xf5e7e
    HEADER_INLINE void Load(CMemoryStream *); // 0xf89cc

    std::vector<CContainerSegment> m_unk_4; // +0x4
    glitch::core::stringc m_unk_10; // +0x10
    float m_unk_14; // +0x14
    float m_unk_18; // +0x18
    float m_unk_1C; // +0x1C
    float m_unk_20; // +0x20
};
SIZE_IS(CComponentHighway, 0x24);
AT(CComponentHighway, m_unk_4, 0x4);
AT(CComponentHighway, m_unk_18, 0x18);
AT(CComponentHighway, m_unk_20, 0x20);

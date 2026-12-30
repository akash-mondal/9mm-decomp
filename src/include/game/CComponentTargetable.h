#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/IComponentBase.h"
#include "game/CContainerCapsule.h"

// size 0x24
struct CComponentTargetable : IComponentBase {
    HEADER_INLINE virtual ~CComponentTargetable() HEADER_EMPTY_BODY // slot +0x00 0xe5242

    HEADER_INLINE CComponentTargetable() throw(); // 0xe4c86
    HEADER_INLINE void Load(CMemoryStream *); // 0xe57b2

    bool m_unk_4; // +0x4
    bool m_unk_5; // +0x5
    bool m_unk_6; // +0x6
    bool m_unk_7; // +0x7
    bool m_unk_8; // +0x8
    std::vector<CContainerCapsule> m_unk_C; // +0xC
    glitch::core::stringc m_unk_18; // +0x18
    glitch::core::stringc m_unk_1C; // +0x1C
    glitch::core::stringc m_unk_20; // +0x20
};
SIZE_IS(CComponentTargetable, 0x24);
AT(CComponentTargetable, m_unk_4, 0x4);
AT(CComponentTargetable, m_unk_8, 0x8);
AT(CComponentTargetable, m_unk_20, 0x20);

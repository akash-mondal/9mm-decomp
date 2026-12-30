#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/IComponentBase.h"
#include "game/CContainerAnimation.h"
#include "game/CContainerAnimation_.h"
#include "game/CContainerAnimation__.h"

// size 0x44
struct CComponentHealth : IComponentBase {
    HEADER_INLINE virtual ~CComponentHealth() HEADER_EMPTY_BODY // slot +0x00 0xa5470

    HEADER_INLINE CComponentHealth() throw(); // 0xa4d38
    HEADER_INLINE void Load(CMemoryStream *); // 0xa5a7a

    float m_unk_4; // +0x4
    bool m_unk_8; // +0x8
    int m_unk_C; // +0xC
    std::vector<CContainerAnimation> m_unk_10; // +0x10
    std::vector<CContainerAnimation_> m_unk_1C; // +0x1C
    std::vector<CContainerAnimation__> m_unk_28; // +0x28
    glitch::core::stringc m_unk_34; // +0x34
    glitch::core::stringc m_unk_38; // +0x38
    glitch::core::stringc m_unk_3C; // +0x3C
    glitch::core::stringc m_unk_40; // +0x40
};
SIZE_IS(CComponentHealth, 0x44);
AT(CComponentHealth, m_unk_4, 0x4);
AT(CComponentHealth, m_unk_28, 0x28);
AT(CComponentHealth, m_unk_40, 0x40);

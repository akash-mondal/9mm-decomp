#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/IComponentBase.h"

// size 0x14
struct CComponentPlayerAnimation : IComponentBase {
    HEADER_INLINE virtual ~CComponentPlayerAnimation(); // slot +0x00 0xbfbb6

    HEADER_INLINE CComponentPlayerAnimation() throw(); // 0xbdc66
    HEADER_INLINE void Load(CMemoryStream *); // 0xbfe28

    glitch::core::stringc m_unk_4; // +0x4
    std::vector<CContainerAnimFile_> m_unk_8; // +0x8
};
SIZE_IS(CComponentPlayerAnimation, 0x14);
AT(CComponentPlayerAnimation, m_unk_4, 0x4);
AT(CComponentPlayerAnimation, m_unk_8, 0x8);

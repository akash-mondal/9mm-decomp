#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

// size 0xC
struct CContainerJump {
    HEADER_INLINE void Load(CMemoryStream *); // 0xa8732

    glitch::core::stringc m_unk_0; // +0x0
    float m_unk_4; // +0x4
    float m_unk_8; // +0x8
};
SIZE_IS(CContainerJump, 0xC);
AT(CContainerJump, m_unk_0, 0x0);
AT(CContainerJump, m_unk_8, 0x8);

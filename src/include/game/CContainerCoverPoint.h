#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

// size 0x20
struct CContainerCoverPoint {
    HEADER_INLINE void Load(CMemoryStream *); // 0xf0aec

    float m_unk_0; // +0x0
    float m_unk_4; // +0x4
    float m_unk_8; // +0x8
    float m_unk_C; // +0xC
    float m_unk_10; // +0x10
    float m_unk_14; // +0x14
    bool m_unk_18; // +0x18
    bool m_unk_19; // +0x19
    bool m_unk_1A; // +0x1A
    float m_unk_1C; // +0x1C
};
SIZE_IS(CContainerCoverPoint, 0x20);
AT(CContainerCoverPoint, m_unk_0, 0x0);
AT(CContainerCoverPoint, m_unk_14, 0x14);
AT(CContainerCoverPoint, m_unk_1C, 0x1C);

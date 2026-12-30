#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/IComponentBase.h"

// size 0x18
struct CComponentLight : IComponentBase {
    HEADER_INLINE virtual ~CComponentLight() HEADER_EMPTY_BODY // slot +0x00 0xab55c

    HEADER_INLINE void Load(CMemoryStream *); // 0xab570

    int m_unk_4; // +0x4
    unsigned char m_unk_8; // +0x8
    unsigned char m_unk_9; // +0x9
    unsigned char m_unk_A; // +0xA
    unsigned char m_unk_B; // +0xB
    bool m_unk_C; // +0xC
    float m_unk_10; // +0x10
    float m_unk_14; // +0x14
};
SIZE_IS(CComponentLight, 0x18);
AT(CComponentLight, m_unk_4, 0x4);
AT(CComponentLight, m_unk_B, 0xB);
AT(CComponentLight, m_unk_14, 0x14);

#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/IComponentBase.h"

// size 0x20
struct CComponentThrowMotion : IComponentBase {
    HEADER_INLINE virtual ~CComponentThrowMotion() HEADER_EMPTY_BODY // slot +0x00 0xf6d34

    HEADER_INLINE void Load(CMemoryStream *); // 0xf6038

    float m_unk_4; // +0x4
    int m_unk_8; // +0x8
    float m_unk_C; // +0xC
    float m_unk_10; // +0x10
    float m_unk_14; // +0x14
    int m_unk_18; // +0x18
    int m_unk_1C; // +0x1C
};
SIZE_IS(CComponentThrowMotion, 0x20);
AT(CComponentThrowMotion, m_unk_4, 0x4);
AT(CComponentThrowMotion, m_unk_10, 0x10);
AT(CComponentThrowMotion, m_unk_1C, 0x1C);

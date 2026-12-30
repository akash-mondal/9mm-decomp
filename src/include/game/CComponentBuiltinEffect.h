#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/IComponentBase.h"

// size 0x14
struct CComponentBuiltinEffect : IComponentBase {
    HEADER_INLINE virtual ~CComponentBuiltinEffect() HEADER_EMPTY_BODY // slot +0x00 0x9adfa

    HEADER_INLINE CComponentBuiltinEffect(); // 0x9aba8
    HEADER_INLINE void Load(CMemoryStream *); // 0x9ada8

    glitch::core::stringc m_unk_4; // +0x4
    int m_unk_8; // +0x8
    glitch::core::stringc m_unk_C; // +0xC
    bool m_unk_10; // +0x10
};
SIZE_IS(CComponentBuiltinEffect, 0x14);
AT(CComponentBuiltinEffect, m_unk_4, 0x4);
AT(CComponentBuiltinEffect, m_unk_10, 0x10);

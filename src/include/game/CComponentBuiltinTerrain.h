#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/IComponentBase.h"

// size 0x1C
struct CComponentBuiltinTerrain : IComponentBase {
    HEADER_INLINE virtual ~CComponentBuiltinTerrain() HEADER_EMPTY_BODY // slot +0x00 0xf7bbc

    HEADER_INLINE CComponentBuiltinTerrain(); // 0xf5de8
    HEADER_INLINE void Load(CMemoryStream *); // 0xf62ea

    int m_unk_4; // +0x4
    int m_unk_8; // +0x8
    int m_unk_C; // +0xC
    int m_unk_10; // +0x10
    float m_unk_14; // +0x14
    glitch::core::stringc m_unk_18; // +0x18
};
SIZE_IS(CComponentBuiltinTerrain, 0x1C);
AT(CComponentBuiltinTerrain, m_unk_4, 0x4);
AT(CComponentBuiltinTerrain, m_unk_10, 0x10);
AT(CComponentBuiltinTerrain, m_unk_18, 0x18);

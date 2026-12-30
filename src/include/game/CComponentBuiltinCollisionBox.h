#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/IComponentBase.h"

// size 0x2C
struct CComponentBuiltinCollisionBox : IComponentBase {
    HEADER_INLINE virtual ~CComponentBuiltinCollisionBox() HEADER_EMPTY_BODY // slot +0x00 0xf7020

    HEADER_INLINE void Load(CMemoryStream *); // 0xf611c

    float m_unk_4; // +0x4
    float m_unk_8; // +0x8
    float m_unk_C; // +0xC
    int m_unk_10; // +0x10
    int m_unk_14; // +0x14
    int m_unk_18; // +0x18
    int m_unk_1C; // +0x1C
    int m_unk_20; // +0x20
    int m_unk_24; // +0x24
    int m_unk_28; // +0x28
};
SIZE_IS(CComponentBuiltinCollisionBox, 0x2C);
AT(CComponentBuiltinCollisionBox, m_unk_4, 0x4);
AT(CComponentBuiltinCollisionBox, m_unk_18, 0x18);
AT(CComponentBuiltinCollisionBox, m_unk_28, 0x28);

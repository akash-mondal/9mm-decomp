#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/IComponentBase.h"

// size 0x14
struct CComponentBuiltinCollisionPlane : IComponentBase {
    HEADER_INLINE virtual ~CComponentBuiltinCollisionPlane() HEADER_EMPTY_BODY // slot +0x00 0xf6ff2

    HEADER_INLINE void Load(CMemoryStream *); // 0xf60d6

    float m_unk_4; // +0x4
    float m_unk_8; // +0x8
    int m_unk_C; // +0xC
    int m_unk_10; // +0x10
};
SIZE_IS(CComponentBuiltinCollisionPlane, 0x14);
AT(CComponentBuiltinCollisionPlane, m_unk_4, 0x4);
AT(CComponentBuiltinCollisionPlane, m_unk_10, 0x10);

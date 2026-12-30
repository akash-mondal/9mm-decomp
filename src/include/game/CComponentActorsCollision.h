#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/IComponentBase.h"

// size 0x10
struct CComponentActorsCollision : IComponentBase {
    HEADER_INLINE virtual ~CComponentActorsCollision() HEADER_EMPTY_BODY // slot +0x00 0x828ca

    HEADER_INLINE void Load(CMemoryStream *); // 0x828de

    float m_unk_4; // +0x4
    float m_unk_8; // +0x8
    float m_unk_C; // +0xC
};
SIZE_IS(CComponentActorsCollision, 0x10);
AT(CComponentActorsCollision, m_unk_4, 0x4);
AT(CComponentActorsCollision, m_unk_C, 0xC);

#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/IComponentBase.h"

// size 0x10
struct CComponentPlayerObjective : IComponentBase {
    HEADER_INLINE virtual ~CComponentPlayerObjective() HEADER_EMPTY_BODY // slot +0x00 0xf6df8

    HEADER_INLINE void Load(CMemoryStream *); // 0xf6448

    bool m_unk_4; // +0x4
    int m_unk_8; // +0x8
    float m_unk_C; // +0xC
};
SIZE_IS(CComponentPlayerObjective, 0x10);
AT(CComponentPlayerObjective, m_unk_4, 0x4);
AT(CComponentPlayerObjective, m_unk_C, 0xC);

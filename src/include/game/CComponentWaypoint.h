#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/IComponentBase.h"

// size 0x2C
struct CComponentWaypoint : IComponentBase {
    HEADER_INLINE virtual ~CComponentWaypoint(); // slot +0x00 0xf6caa

    HEADER_INLINE void Load(CMemoryStream *); // 0xf638e

    int m_unk_4; // +0x4
    bool m_unk_8; // +0x8
    float m_unk_C; // +0xC
    float m_unk_10; // +0x10
    float m_unk_14; // +0x14
    int m_unk_18; // +0x18
    bool m_unk_1C; // +0x1C
    bool m_unk_1D; // +0x1D
    bool m_unk_1E; // +0x1E
    bool m_unk_1F; // +0x1F
    bool m_unk_20; // +0x20
    float m_unk_24; // +0x24
    bool m_unk_28; // +0x28
};
SIZE_IS(CComponentWaypoint, 0x2C);
AT(CComponentWaypoint, m_unk_4, 0x4);
AT(CComponentWaypoint, m_unk_1C, 0x1C);
AT(CComponentWaypoint, m_unk_28, 0x28);

#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/IComponentBase.h"

// size 0xC
struct CComponentZonesOcclusion : IComponentBase {
    HEADER_INLINE virtual ~CComponentZonesOcclusion() HEADER_EMPTY_BODY // slot +0x00 0x1ce22

    HEADER_INLINE void Load(CMemoryStream *); // 0x1e3e6

    int m_unk_4; // +0x4
    int m_unk_8; // +0x8
};
SIZE_IS(CComponentZonesOcclusion, 0xC);
AT(CComponentZonesOcclusion, m_unk_4, 0x4);
AT(CComponentZonesOcclusion, m_unk_8, 0x8);

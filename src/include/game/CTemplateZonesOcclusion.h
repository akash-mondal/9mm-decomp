#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/CComponentZonesOcclusion.h"

// size about 0x10 (never allocated alone)
struct CTemplateZonesOcclusion : CComponentZonesOcclusion {

    HEADER_INLINE void Load(CMemoryStream *); // 0x1e416

    int m_unk_C; // +0xC
};
SIZE_IS(CTemplateZonesOcclusion, 0x10); // estimated
AT(CTemplateZonesOcclusion, m_unk_C, 0xC);

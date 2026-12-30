#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/IComponentBase.h"

// size about 0x10 (never allocated alone)
struct CTemplateZonesOcclusion : IComponentBase {
    HEADER_INLINE virtual ~CTemplateZonesOcclusion() HEADER_EMPTY_BODY // slot +0x00 0x1cc66

    HEADER_INLINE void Load(CMemoryStream *); // 0x1e416

    char pad_4[8]; // +0x4
    int m_unk_C; // +0xC
};
SIZE_IS(CTemplateZonesOcclusion, 0x10); // estimated
AT(CTemplateZonesOcclusion, m_unk_C, 0xC);

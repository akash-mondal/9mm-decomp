#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/CComponentBase.h"
#include "game/CComponentLensFlare.h"

// size about 0x50 (never allocated alone)
struct CTemplateSun : CComponentBase, CComponentLensFlare {
    HEADER_INLINE virtual ~CTemplateSun() HEADER_EMPTY_BODY // slot +0x00 0x2054a

    HEADER_INLINE CTemplateSun(); // 0x1ee9e
    HEADER_INLINE void Load(CMemoryStream *); // 0x20c18
};
SIZE_IS(CTemplateSun, 0x50); // estimated

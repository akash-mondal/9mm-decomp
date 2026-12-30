#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/CComponentBase.h"
#include "game/CComponentBuiltinPlane.h"
#include "game/CComponentZonesLink.h"

// size 0x58
struct CTemplatePortal : CComponentBase, CComponentZonesLink, CComponentBuiltinPlane {
    HEADER_INLINE virtual ~CTemplatePortal() HEADER_EMPTY_BODY // slot +0x00 0x112466

    HEADER_INLINE CTemplatePortal(); // 0x112260
    HEADER_INLINE void Load(CMemoryStream *); // 0x112484
};
SIZE_IS(CTemplatePortal, 0x58);

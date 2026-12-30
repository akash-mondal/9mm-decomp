#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/IComponentBase.h"

// size about 0x4 (never allocated alone)
struct CComponentPortalList : IComponentBase {
    HEADER_INLINE virtual ~CComponentPortalList() HEADER_EMPTY_BODY // slot +0x00 0xf6dca
};
SIZE_IS(CComponentPortalList, 0x4); // estimated

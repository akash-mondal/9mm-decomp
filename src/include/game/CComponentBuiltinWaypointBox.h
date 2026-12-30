#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/IComponentBase.h"

// size about 0x4 (never allocated alone)
struct CComponentBuiltinWaypointBox : IComponentBase {
    HEADER_INLINE virtual ~CComponentBuiltinWaypointBox() HEADER_EMPTY_BODY // slot +0x00 0xf6f3a
};
SIZE_IS(CComponentBuiltinWaypointBox, 0x4); // estimated

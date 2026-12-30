#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/IComponentBase.h"

// size about 0x4 (never allocated alone)
struct CComponentBuiltinColors : IComponentBase {
    HEADER_INLINE virtual ~CComponentBuiltinColors() HEADER_EMPTY_BODY // slot +0x00 0xf6fc4
};
SIZE_IS(CComponentBuiltinColors, 0x4); // estimated

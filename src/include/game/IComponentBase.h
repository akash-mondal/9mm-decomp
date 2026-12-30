#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

// size about 0x4 (never allocated alone)
struct IComponentBase {
    HEADER_INLINE virtual ~IComponentBase() HEADER_EMPTY_BODY // slot +0x00 0x1ce50
};
SIZE_IS(IComponentBase, 0x4); // estimated

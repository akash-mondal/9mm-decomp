#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

// size about 0x4 (never allocated alone)
struct IUpdatable {
    HEADER_INLINE virtual ~IUpdatable(); // slot +0x00 0x6b34
    virtual void update(float) = 0; // slot +0x08
};
SIZE_IS(IUpdatable, 0x4); // estimated

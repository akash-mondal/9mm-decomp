#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/IEvent.h"

// size about 0x38 (never allocated alone)
struct EvStickMove : IEvent {
    virtual int GetSize() const; // slot +0x00 0x400d2
};
SIZE_IS(EvStickMove, 0x38); // estimated

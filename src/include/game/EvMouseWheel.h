#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/IEvent.h"

// size about 0x38 (never allocated alone)
struct EvMouseWheel : IEvent {
    virtual int GetSize() const; // slot +0x00 0x1b9f12
};
SIZE_IS(EvMouseWheel, 0x38); // estimated

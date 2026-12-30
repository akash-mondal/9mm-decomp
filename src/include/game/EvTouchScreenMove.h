#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/IEvent.h"

// size about 0x38 (never allocated alone)
struct EvTouchScreenMove : IEvent {
    virtual int GetSize() const; // slot +0x00 0x8214
};
SIZE_IS(EvTouchScreenMove, 0x38); // estimated

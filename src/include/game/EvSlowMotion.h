#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/IEvent.h"

// size about 0x38 (never allocated alone)
struct EvSlowMotion : IEvent {
    virtual int GetSize() const; // slot +0x00 0x6147c
};
SIZE_IS(EvSlowMotion, 0x38); // estimated

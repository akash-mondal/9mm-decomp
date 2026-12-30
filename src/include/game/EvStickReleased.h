#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/IEvent.h"

// size about 0x38 (never allocated alone)
struct EvStickReleased : IEvent {
    virtual int GetSize() const; // slot +0x00 0x400dc
};
SIZE_IS(EvStickReleased, 0x38); // estimated

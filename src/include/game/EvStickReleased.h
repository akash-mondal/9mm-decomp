#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/IEvent.h"

// id 0xE, without a payload (GetSize still returns 0x10)
struct EvStickReleased : IEvent {
    EvStickReleased() : IEvent(0xE) {}
    HEADER_INLINE virtual int GetSize() const; // slot +0x00 0x400dc
};
SIZE_IS(EvStickReleased, 0x8);

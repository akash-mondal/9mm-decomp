#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/IEvent.h"

// size 0x8; only an id: 0x18, 0x1E, 0x1F, 0x20, 0x22, 0x23
struct EvGeneric : IEvent {
    EvGeneric() {}
    EvGeneric(unsigned int id) : IEvent(id) {}
    HEADER_INLINE virtual int GetSize() const; // slot +0x00 0x61472
};
SIZE_IS(EvGeneric, 0x8);

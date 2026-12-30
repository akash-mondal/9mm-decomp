#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/IEvent.h"

// size 0x8
struct EvGenericParam : IEvent {
    EvGenericParam() {}
    EvGenericParam(unsigned int id) : IEvent(id) {}
    HEADER_INLINE virtual int GetSize() const; // slot +0x00 0x110214
};
SIZE_IS(EvGenericParam, 0x8);

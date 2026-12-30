#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

// size about 0x4 (never allocated alone)
struct IEventRecv {
    IEventRecv() __attribute__((always_inline)) {}
    HEADER_INLINE virtual ~IEventRecv() HEADER_EMPTY_BODY // slot +0x00 0x25f98
    virtual void onEvent(const IEvent *, const EventManager *) = 0; // slot +0x08
};
SIZE_IS(IEventRecv, 0x4); // estimated

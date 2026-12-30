#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

namespace glitch {
// size about 0x4 (never allocated alone)
struct IEventReceiver {
    HEADER_INLINE virtual ~IEventReceiver() HEADER_EMPTY_BODY // slot +0x00 0x1b9fa8
    virtual bool onEvent(const glitch::SEvent &) = 0; // slot +0x08
};
}
SIZE_IS(glitch::IEventReceiver, 0x4); // estimated

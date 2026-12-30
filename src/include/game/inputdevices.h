#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/IEventReceiver.h"

// size about 0x4 (never allocated alone)
struct inputdevices : glitch::IEventReceiver {
    HEADER_INLINE virtual ~inputdevices() HEADER_EMPTY_BODY // slot +0x00 0x1b9f7a
    HEADER_INLINE virtual bool onEvent(const glitch::SEvent &); // slot +0x08 0x1ba1be

    HEADER_INLINE static inputdevices *inst(); // 0x1b9fbb
};
SIZE_IS(inputdevices, 0x4); // estimated

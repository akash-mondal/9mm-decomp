#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/IEvent.h"

// size about 0x38 (never allocated alone)
struct EvJoystick : IEvent {
    virtual int GetSize() const; // slot +0x00 0x1b9f1c

    static int s_currentAxis; // 0x518c14
    static int s_sendOnlyAxis; // 0x518c10
};
SIZE_IS(EvJoystick, 0x38); // estimated

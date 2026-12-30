#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/AccelerometerBase.h"
#include "glitch/IEventReceiver.h"

// size 0x60
struct AccelerometerMacOSX : AccelerometerBase, glitch::IEventReceiver {
    virtual ~AccelerometerMacOSX(); // slot +0x00 0x1c9e34
    virtual bool onEvent(const glitch::SEvent &); // slot +0x10 0x1c9da6

    AccelerometerMacOSX(); // 0x1c9ebe

    static AccelerometerMacOSX *Singleton; // 0x5191d8
};
SIZE_IS(AccelerometerMacOSX, 0x60);

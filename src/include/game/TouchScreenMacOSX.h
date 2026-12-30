#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/TouchScreenBase.h"
#include "glitch/IEventReceiver.h"

// size 0x18
struct TouchScreenMacOSX : TouchScreenBase, glitch::IEventReceiver {
    virtual ~TouchScreenMacOSX(); // slot +0x00 0x1ca1ee
    virtual bool onEvent(const glitch::SEvent &); // slot +0x2C 0x1ca32e

    TouchScreenMacOSX(glitch::core::rect<short>); // 0x1ca278
    void OnInterrupt(); // 0x1ca15c

    static bool isDown; // 0x5191e0
    static TouchScreenMacOSX *Singleton[7]; // 0x5191e4
};
SIZE_IS(TouchScreenMacOSX, 0x18);

#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/GyroscopeBase.h"
#include "glitch/IEventReceiver.h"

// size 0x60
struct GyroscopeMacOSX : GyroscopeBase, glitch::IEventReceiver {
    virtual ~GyroscopeMacOSX(); // slot +0x00 0x1ca014
    virtual bool onEvent(const glitch::SEvent &); // slot +0x10 0x1c9f86

    GyroscopeMacOSX(); // 0x1ca09e

    static GyroscopeMacOSX *Singleton; // 0x5191dc
};
SIZE_IS(GyroscopeMacOSX, 0x60);

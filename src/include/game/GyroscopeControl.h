#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

// size about 0x4 (never allocated alone)
struct GyroscopeControl {
    // the three axes of a measured value
    struct SAxes {
        float X;
        float Y;
        float Z;
    };

    virtual ~GyroscopeControl(); // slot +0x00 0x179d9a
    virtual void onEvent(float, float, float, float, float, float); // slot +0x08 0x179d8e
    virtual void UseGyroscope(bool); // slot +0x0C 0x179d94

    GyroscopeControl(); // 0x179d80
};
SIZE_IS(GyroscopeControl, 0x4); // estimated

#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

namespace glitch { namespace os {
// size not seen
struct Timer {
    static unsigned int getTime(); // 0x333258
    static float getSpeed(); // 0x3332e4
    static bool isStopped(); // 0x3332f0
    static unsigned int getRealTime(); // 0x33333a
    static void setTime(unsigned int); // 0x333374
    static void tick(); // 0x333394
    static void stopTimer(); // 0x3333ac
    static void initTimer(); // 0x33343a
    static void setSpeed(float); // 0x333452
    static void startTimer(); // 0x333522

    static unsigned int StaticTime; // 0x51cc30
    static unsigned int StartRealTime; // 0x51cc2c
    static unsigned int LastVirtualTime; // 0x51cc28
    static float VirtualTimerSpeed; // 0x51cc20
    static int VirtualTimerStopCounter; // 0x51cc24
    static int TickCount; // 0x51cc34
};
}}

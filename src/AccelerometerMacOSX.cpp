#include "game/AccelerometerMacOSX.h"
#include <stdio.h>

extern char vt_0052ae88[];
extern char vt_0052aea4[];

AccelerometerMacOSX *AccelerometerMacOSX::Singleton = 0;

bool AccelerometerMacOSX::onEvent(const glitch::SEvent &) __attribute__((noinline))
{
    return false;
}

AccelerometerMacOSX::AccelerometerMacOSX()
{
    *reinterpret_cast<void **>(this) = vt_0052ae88;
    *reinterpret_cast<void **>(static_cast<glitch::IEventReceiver *>(this)) = vt_0052aea4;

    if (Singleton)
        printf("assert %s failed(%d) %s\n", "0 == Singleton", 0xd,
               "/Developer/Gameloft/9mm/trunk/prj/MacOsx/../../src/IO/Accelerometer/AccelerometerMacOSX.cpp");
    Singleton = this;
}

AccelerometerMacOSX::~AccelerometerMacOSX()
{
    if (!Singleton)
        printf("assert %s failed(%d) %s\n", "Singleton", 0x12,
               "/Developer/Gameloft/9mm/trunk/prj/MacOsx/../../src/IO/Accelerometer/AccelerometerMacOSX.cpp");
    Singleton = 0;
}

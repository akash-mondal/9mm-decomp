#include "glitch/ps/PSConstants.h"
#include "game/AccelerometerMacOSX.h"
#include <stdio.h>

AccelerometerMacOSX *AccelerometerMacOSX::Singleton = 0;

AccelerometerMacOSX::AccelerometerMacOSX()
{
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

// place unknown
bool AccelerometerMacOSX::onEvent(const glitch::SEvent &) {
    return false;
}

#include "game/GyroscopeMacOSX.h"
#include <stdio.h>

GyroscopeMacOSX *GyroscopeMacOSX::Singleton = 0;

__attribute__((noinline)) bool GyroscopeMacOSX::onEvent(const glitch::SEvent &)
{
    return false;
}

GyroscopeMacOSX::GyroscopeMacOSX()
{
    if (Singleton)
        printf("assert %s failed(%d) %s\n", "0 == Singleton", 0xd,
               "/Developer/Gameloft/9mm/trunk/prj/MacOsx/../../src/IO/Gyroscope/GyroscopeMacOSX.cpp");
    Singleton = this;
}

GyroscopeMacOSX::~GyroscopeMacOSX()
{
    if (!Singleton)
        printf("assert %s failed(%d) %s\n", "Singleton", 0x12,
               "/Developer/Gameloft/9mm/trunk/prj/MacOsx/../../src/IO/Gyroscope/GyroscopeMacOSX.cpp");
    Singleton = 0;
}

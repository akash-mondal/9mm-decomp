#include "glitch/ps/PSConstants.h"
#include "game/GyroscopeMacOSX.h"
#include <stdio.h>

GyroscopeMacOSX *GyroscopeMacOSX::Singleton = 0;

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

// place unknown
bool GyroscopeMacOSX::onEvent(const glitch::SEvent &)
{
    return false;
}

#include "glitch/ps/PSConstants.h"

#include "game/GyroscopeControl.h"

#include <cstdio>

struct GyroscopeControl;

struct GyroscopeBase {
    void RegisterForEvents(GyroscopeControl *);
};

struct GyroscopeMacOSX : GyroscopeBase {
    static GyroscopeMacOSX *Singleton;
};

GyroscopeControl::GyroscopeControl()
{
}

void GyroscopeControl::onEvent(float, float, float, float, float, float)
{
}

void GyroscopeControl::UseGyroscope(bool)
{
}

// place unknown

GyroscopeControl::~GyroscopeControl()
{
    if (!GyroscopeMacOSX::Singleton)
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x11,
               "../../src/IO/Gyroscope/GyroscopeMacOSX.h");
    GyroscopeMacOSX::Singleton->RegisterForEvents(NULL);
}

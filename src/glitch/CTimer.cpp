#include "glitch/CTimer.h"
#include "glitch/os/Timer.h"
#include "functions.h"
#include "globals.h"

unsigned int glitch::CTimer::getRealTime() const
{
    return glitch::os::Timer::getRealTime();
}

unsigned int glitch::CTimer::getTime() const
{
    return glitch::os::Timer::getTime();
}

void glitch::CTimer::setTime(unsigned int value)
{
    glitch::os::Timer::setTime(value);
}

void glitch::CTimer::stop()
{
    glitch::os::Timer::stopTimer();
}

float glitch::CTimer::getSpeed() const
{
    return glitch::os::Timer::getSpeed();
}

void glitch::CTimer::tick()
{
    glitch::os::Timer::tick();
}

bool glitch::CTimer::isStopped() const
{
    return glitch::os::Timer::isStopped();
}

void glitch::CTimer::start()
{
    glitch::os::Timer::startTimer();
}

void glitch::CTimer::setSpeed(float value)
{
    glitch::os::Timer::setSpeed(value);
}

glitch::CTimer::~CTimer()
{
}

#include "glitch/video/CNullDriver.h"
#include "functions.h"
#include "globals.h"

bool glitch::video::CNullDriver::getFrontFace() const
{
    return 0;
}

bool glitch::video::CNullDriver::getBlendEnable() const
{
    return 0;
}

void glitch::video::CNullDriver::clearBuffers(int value)
{
}

bool glitch::video::CNullDriver::getCullFace() const
{
    return 0;
}

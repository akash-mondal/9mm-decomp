#include "glitch/video/CNullDriver.h"
#include "functions.h"
#include "globals.h"

bool glitch::video::CNullDriver::getPolygonOffsetPointEnable() const
{
    return 0;
}

bool glitch::video::CNullDriver::getPolygonOffsetFillEnable() const
{
    return 0;
}

bool glitch::video::CNullDriver::getDepthMask() const
{
    return 1;
}

bool glitch::video::CNullDriver::getPolygonOffsetLineEnable() const
{
    return 0;
}

bool glitch::video::CNullDriver::getDitherEnable() const
{
    return 0;
}

float glitch::video::CNullDriver::getClearDepth() const
{
    return 0.0f;
}

bool glitch::video::CNullDriver::getPolygonModeBack() const
{
    return 0;
}

bool glitch::video::CNullDriver::getPolygonModeFront() const
{
    return 0;
}

void glitch::video::CNullDriver::getDepthRange(float &value, float &value2) const
{
    value = 0.0f;
    value2 = 1.0f;
}

float glitch::video::CNullDriver::getLineWidth() const
{
    return 1.0f;
}

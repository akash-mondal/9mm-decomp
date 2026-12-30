#include "glitch/video/CNullDriver.h"
#include "functions.h"
#include "globals.h"
#include "glitch/video/SColor.h"

void glitch::video::CNullDriver::setCullFaceEnable(bool value)
{
}

void glitch::video::CNullDriver::setColorMask(bool enabled, bool enabled2, bool enabled3, bool enabled4)
{
}

void glitch::video::CNullDriver::setBlendFunc(glitch::video::E_BLEND_FACTOR e_BLEND_FACTOR, glitch::video::E_BLEND_FACTOR e_BLEND_FACTOR2)
{
}

void glitch::video::CNullDriver::setCullFace(glitch::video::E_FACE_SIDE value)
{
}

void glitch::video::CNullDriver::setClearColor(glitch::video::SColor value)
{
}

void glitch::video::CNullDriver::setClearDepth(float value)
{
}

void glitch::video::CNullDriver::setDepthMask(bool value)
{
}

void glitch::video::CNullDriver::setDepthFunc(glitch::video::E_COMPARE_FUNC value)
{
}

void glitch::video::CNullDriver::setDepthTestEnable(bool value)
{
}

void glitch::video::CNullDriver::setFrontFace(glitch::video::E_FACE_WINDING value)
{
}

void glitch::video::CNullDriver::setBlendEquation(glitch::video::E_BLEND_EQUATION value)
{
}

void glitch::video::CNullDriver::setBlendColor(glitch::video::SColor value)
{
}

void glitch::video::CNullDriver::setBlendEnable(bool value)
{
}

unsigned char glitch::video::CNullDriver::getClearStencil() const
{
    return 0;
}

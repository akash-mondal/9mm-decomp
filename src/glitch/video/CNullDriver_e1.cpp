#include "glitch/video/CNullDriver.h"
#include "functions.h"
#include "globals.h"
#include "glitch/core/position2d.h"
#include "glitch/video/ITexture.h"

glitch::video::E_FACE_WINDING glitch::video::CNullDriver::getFrontFace() const
{
    return static_cast<glitch::video::E_FACE_WINDING>(0);
}

bool glitch::video::CNullDriver::getBlendEnable() const
{
    return 0;
}

void glitch::video::CNullDriver::clearBuffers(int value)
{
}

glitch::video::E_FACE_SIDE glitch::video::CNullDriver::getCullFace() const
{
    return static_cast<glitch::video::E_FACE_SIDE>(0);
}

bool glitch::video::CNullDriver::getCullFaceEnable() const
{
    return 0;
}

glitch::video::E_BLEND_EQUATION glitch::video::CNullDriver::getBlendEquation() const
{
    return static_cast<glitch::video::E_BLEND_EQUATION>(0);
}

bool glitch::video::CNullDriver::endScene2D()
{
    return 1;
}

bool glitch::video::CNullDriver::beginScene2D()
{
    return 1;
}

int glitch::video::CNullDriver::swapBuffers(int value)
{
    return 1;
}

bool glitch::video::CNullDriver::captureFramebufferImpl(const boost::intrusive_ptr<glitch::video::ITexture> &intrusive_ptr2, const glitch::core::position2d<int> &position2d2, const glitch::core::recti &recti2, unsigned char value, glitch::video::E_TEXTURE_CUBE_MAP_FACE e_TEXTURE_CUBE_MAP_FACE, bool enabled)
{
    return 0;
}

bool glitch::video::CNullDriver::beginScene()
{
    return 1;
}

void glitch::video::CNullDriver::getColorMask(bool &enabled, bool &enabled2, bool &enabled3, bool &enabled4) const
{
    enabled4 = 1;
    enabled3 = 1;
    enabled2 = 1;
    enabled = 1;
}

void glitch::video::CNullDriver::getBlendFunc(glitch::video::E_BLEND_FACTOR &e_BLEND_FACTOR, glitch::video::E_BLEND_FACTOR &e_BLEND_FACTOR2) const
{
    *reinterpret_cast<unsigned int *>(&e_BLEND_FACTOR) = 1;
    *reinterpret_cast<unsigned int *>(&e_BLEND_FACTOR2) = 0;
}

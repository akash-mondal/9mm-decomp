#include "glitch/video/CNullDriver.h"
#include "functions.h"
#include "globals.h"

bool glitch::video::CNullDriver::getStencilOpZFail() const
{
    return 0;
}

int glitch::video::CNullDriver::getStencilFuncMask(bool *enabled) const
{
    return 0xff;
}

bool glitch::video::CNullDriver::getStencilFuncRef(bool *enabled) const
{
    return 0;
}

int *glitch::video::CNullDriver::getScissor() const
{
    return &reinterpret_cast<int *>((&*m_unk_A0.end())[-1].get())[7];
}

bool glitch::video::CNullDriver::getScissorEnable() const
{
    return 0;
}

unsigned char glitch::video::CNullDriver::getStencilMask(bool *enabled) const
{
    return 0xff;
}

bool glitch::video::CNullDriver::getStencilTestEnable() const
{
    return 0;
}

float glitch::video::CNullDriver::getSampleCoverageValue() const
{
    return 0.0f;
}

bool glitch::video::CNullDriver::getSampleCoverageEnable() const
{
    return 0;
}

bool glitch::video::CNullDriver::getStencilOpZPass() const
{
    return 0;
}

bool glitch::video::CNullDriver::getStencilOpFail() const
{
    return 0;
}

int glitch::video::CNullDriver::getStencilFunc() const
{
    return 7;
}

bool glitch::video::CNullDriver::getSampleCoverageInvert() const
{
    return 0;
}

bool glitch::video::CNullDriver::getSampleAlphaToCoverageEnable() const
{
    return 0;
}

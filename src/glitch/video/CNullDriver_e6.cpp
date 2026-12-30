#include "glitch/video/CNullDriver.h"
#include "functions.h"
#include "globals.h"
#include "glitch/video/detail/driver/SRenderState.h"

void glitch::video::CNullDriver::setClearStencil(unsigned char value)
{
}

void glitch::video::CNullDriver::setStencilOpZFail(glitch::video::E_STENCIL_OP value)
{
}

void glitch::video::CNullDriver::setStencilFunc(glitch::video::E_COMPARE_FUNC value)
{
}

void glitch::video::CNullDriver::setScissor(const glitch::core::recti &value)
{
}

void glitch::video::CNullDriver::setScissorEnable(bool value)
{
}

void glitch::video::CNullDriver::getRenderState(glitch::video::detail::driver::SRenderState &renderState) const
{
}

void glitch::video::CNullDriver::setStencilMask(unsigned char value)
{
}

void glitch::video::CNullDriver::setStencilFuncMask(unsigned char value)
{
}

void glitch::video::CNullDriver::setStencilTestEnable(bool value)
{
}

void glitch::video::CNullDriver::setRenderState(const glitch::video::detail::driver::SRenderState &value)
{
}

void glitch::video::CNullDriver::setStencilOpZPass(glitch::video::E_STENCIL_OP value)
{
}

void glitch::video::CNullDriver::setStencilOpFail(glitch::video::E_STENCIL_OP value)
{
}

void glitch::video::CNullDriver::setStencilFuncRef(unsigned char value)
{
}

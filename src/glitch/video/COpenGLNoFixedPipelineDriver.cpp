#include "glitch/video/COpenGLNoFixedPipelineDriver.h"
#include "functions.h"
#include "globals.h"
#include "glitch/video/IVideoDriver.h"
#include "glitch/video/CCommonGLDriver.h"
#include "glitch/video/CGLSLShaderHandler.h"
#include "glitch/video/CProgrammableGLDriver.h"

glitch::video::E_DRIVER_TYPE glitch::video::COpenGLNoFixedPipelineDriver::getDriverType() const
{
    return static_cast<glitch::video::E_DRIVER_TYPE>(0x10);
}

bool glitch::video::COpenGLNoFixedPipelineDriver::swapBuffersImpl(int value)
{
    if (value) {
        clearBuffers(value);
    }
    return 0;
}

glitch::video::COpenGLNoFixedPipelineDriver::~COpenGLNoFixedPipelineDriver()
{
    reinterpret_cast<glitch::video::IVideoDriver *>(this)->clearImplementationDependentData();
}

template<> glitch::video::CCommonGLDriver<glitch::video::CProgrammableGLDriver<glitch::video::CGLSLShaderHandler>, glitch::video::detail::CProgrammableGLFunctionPointerSet>::~CCommonGLDriver()
{
}

template<> glitch::video::CCommonGLDriver<glitch::video::CProgrammableGLDriver<glitch::video::CGLSLShaderHandler>, glitch::video::detail::CProgrammableGLFunctionPointerSet>::CFramebuffer::~CFramebuffer()
{
}

#include "glitch/video/COpenGLNoFixedPipelineDriver.h"
#include "functions.h"
#include "globals.h"
#include "glitch/video/IVideoDriver.h"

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

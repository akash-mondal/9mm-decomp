#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/video/CGLSLShaderHandler.h"
#include "glitch/video/CProgrammableGLDriver.h"

namespace glitch { namespace video {
// size 0xD30
struct COpenGLNoFixedPipelineDriver : glitch::video::CProgrammableGLDriver<glitch::video::CGLSLShaderHandler> {
    COpenGLNoFixedPipelineDriver(glitch::IDevice *device) : glitch::video::CProgrammableGLDriver<glitch::video::CGLSLShaderHandler>(device) {}
    virtual ~COpenGLNoFixedPipelineDriver(); // slot +0x00 0x37ffa0
    virtual glitch::video::E_DRIVER_TYPE getDriverType() const; // slot +0x3C 0x37fd40
    virtual bool swapBuffersImpl(int); // slot +0x1F8 0x3802de
};
}}
SIZE_IS(glitch::video::COpenGLNoFixedPipelineDriver, 0xD30);

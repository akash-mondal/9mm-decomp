#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/video/ICodeShaderManager.h"

namespace glitch { namespace video {
// size 0x70
struct CGLSLShaderManager : glitch::video::ICodeShaderManager {
    virtual ~CGLSLShaderManager(); // slot +0x00 0x368a60
    virtual boost::intrusive_ptr<glitch::video::CGLSLShader> createEmptyShader(const char *); // slot +0x14 0x368a80

    CGLSLShaderManager(); // 0x368e72
    boost::intrusive_ptr<glitch::video::IShader> createShaderInternal(const char *, boost::intrusive_ptr<glitch::video::CGLSLShaderCode>, boost::intrusive_ptr<glitch::video::CGLSLShaderCode>); // 0x368982
    boost::intrusive_ptr<glitch::video::CGLSLShaderCode> createShaderCode(const char *, glitch::video::E_SHADER_TYPE, const char *, glitch::io::IReadFile *); // 0x368ac4
    boost::intrusive_ptr<glitch::video::IShader> createShader(const char *, const char *, const char *, const char *, const char *, glitch::io::IReadFile *, glitch::io::IReadFile *); // 0x368d22
};
}}
SIZE_IS(glitch::video::CGLSLShaderManager, 0x70);

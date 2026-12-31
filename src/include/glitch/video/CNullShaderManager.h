#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/video/IShaderManager.h"

namespace glitch { namespace video {
// size about 0x40 (never allocated alone)
struct CNullShaderManager : glitch::video::IShaderManager {
    HEADER_INLINE virtual ~CNullShaderManager() HEADER_EMPTY_BODY // slot +0x00 0x39f35a
    virtual unsigned short removeUnusedShaders(); // slot +0x0C 0x39f254
    virtual boost::intrusive_ptr<glitch::video::CGLSLShader> createEmptyShader(const char *); // slot +0x14 0x39f210

    boost::intrusive_ptr<glitch::video::IShader> createShader(const char *); // 0x39f26a
};
}}
SIZE_IS(glitch::video::CNullShaderManager, 0x40); // estimated

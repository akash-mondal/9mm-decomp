#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

namespace glitch { namespace video {
// size about 0x4 (never allocated alone)
struct CGLSLShaderHandler {
    CGLSLShaderHandler(); // 0x368788
    bool initShaderHandler(glitch::video::IShaderManager *); // 0x368796
    bool doVersionCheck(unsigned int); // 0x3687a0
    HEADER_INLINE void uniformTexture(const glitch::video::CGLSLShader *, unsigned int, int, unsigned int, glitch::video::CProgrammableGLDriver<glitch::video::CGLSLShaderHandler> *, glitch::video::ITexture *) const; // 0x3858c2

    int m_unk_0; // +0x0
};
}}
SIZE_IS(glitch::video::CGLSLShaderHandler, 0x4); // estimated
AT(glitch::video::CGLSLShaderHandler, m_unk_0, 0x0);

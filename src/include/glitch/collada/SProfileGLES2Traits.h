#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

namespace glitch { namespace collada {
// size not seen
struct SProfileGLES2Traits {
    HEADER_INLINE static boost::intrusive_ptr<glitch::video::IShader> createShader(glitch::video::IShaderManager *, glitch::collada::SPass<glitch::collada::SRenderStatesProgrammable> &); // 0x2d4f21
};
}}

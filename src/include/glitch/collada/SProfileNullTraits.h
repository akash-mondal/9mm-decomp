#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

namespace glitch { namespace collada {
// size not seen
struct SProfileNullTraits {
    HEADER_INLINE static boost::intrusive_ptr<glitch::IReferenceCounted> createShader(glitch::video::IShaderManager *, glitch::collada::SPass<glitch::collada::SRenderStatesGLES> &); // 0x2d4df2
};
}}

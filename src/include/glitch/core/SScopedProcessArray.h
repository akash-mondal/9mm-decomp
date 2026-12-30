#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

namespace glitch { namespace core {
// size about 0x4 (never allocated alone), from glitch::core::SScopedProcessArray<unsigned short>
template<typename T0> struct SScopedProcessArray {
    HEADER_INLINE void reset(int); // 0x37d654

    glitch::collada::SMesh *m_mesh; // +0x0
};
}}

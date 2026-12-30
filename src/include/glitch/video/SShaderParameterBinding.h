#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

namespace glitch { namespace video {
// size about 0x4 (never allocated alone)
struct SShaderParameterBinding {

    unsigned short m_unk_0; // +0x0
    unsigned short m_unk_2; // +0x2
};
}}
SIZE_IS(glitch::video::SShaderParameterBinding, 0x4); // estimated
AT(glitch::video::SShaderParameterBinding, m_unk_0, 0x0);
AT(glitch::video::SShaderParameterBinding, m_unk_2, 0x2);

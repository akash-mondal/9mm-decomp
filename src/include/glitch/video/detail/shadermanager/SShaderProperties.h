#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

namespace glitch { namespace video { namespace detail { namespace shadermanager {
// size not seen
struct SShaderProperties {
    SShaderProperties() {}
    int m_unk_0; // insert() stores 0
};
}}}}

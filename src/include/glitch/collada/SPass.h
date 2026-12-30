#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

namespace glitch { namespace collada {
// size about 0x1C (never allocated alone), from glitch::collada::SPass<glitch::collada::SRenderStatesProgrammable>
template<typename T0> struct SPass : T0 {
};
}}

#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/core/CMatrix4.h"

namespace glitch { namespace core {
// size about 0x44 (never allocated alone)
struct STransformNormalComponent : glitch::core::matrix4 {
    explicit STransformNormalComponent(const glitch::core::matrix4 &matrix) : glitch::core::matrix4(matrix) {}

};
}}
SIZE_IS(glitch::core::STransformNormalComponent, 0x44); // estimated

#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/core/CMatrix4.h"

namespace glitch { namespace core {
// size about 0x4C (never allocated alone)
struct STransformPositionComponent : glitch::core::matrix4 {
    STransformPositionComponent(const glitch::core::matrix4 &matrix, const glitch::core::vector3df *scale, const glitch::core::vector3df *offset)
        : glitch::core::matrix4(matrix), m_scale(scale), m_offset(offset) {}
    void setConvertType(void *); // takes the decompression into the matrix

    const glitch::core::vector3df *m_scale; // +0x44, compressed coordinates: factors, 0 if they are plain
    const glitch::core::vector3df *m_offset; // +0x48
};
}}
SIZE_IS(glitch::core::STransformPositionComponent, 0x4C); // estimated
AT(glitch::core::STransformPositionComponent, m_offset, 0x48);

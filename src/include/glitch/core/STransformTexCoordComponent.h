#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/vector2d.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/core/CMatrix4.h"

namespace glitch { namespace core {
// size about 0x4C (never allocated alone)
struct STransformTexCoordComponent : glitch::core::matrix4 {
    STransformTexCoordComponent(const glitch::core::matrix4 &matrix, const glitch::core::vector3df *scale, const glitch::core::vector3df *offset)
        : glitch::core::matrix4(matrix), m_scale(scale), m_offset(offset) {}
    // only inlined in the original
    glitch::core::vector2df transform(const glitch::core::vector3df &position) const
    {
        const float y = position.Y;
        const float x = position.X;
        return glitch::core::vector2df(x * M[0] + y * M[4] + M[8], x * M[1] + y * M[5] + M[9]);
    }
    void setTranslation(const glitch::core::vector2df &translation)
    {
        M[8] = translation.X;
        M[9] = translation.Y;
        definitelyIdentityMatrix = false;
    }
    void postScale(const glitch::core::vector3df &scale)
    {
        const float y = scale.Y;
        const float x = scale.X;
        M[0] *= x;
        M[1] *= x;
        M[4] *= y;
        M[5] *= y;
    }
    void setConvertType(void *); // takes the decompression into the matrix

    const glitch::core::vector3df *m_scale; // +0x44, compressed coordinates: factors, 0 if they are plain
    const glitch::core::vector3df *m_offset; // +0x48
};
}}
SIZE_IS(glitch::core::STransformTexCoordComponent, 0x4C); // estimated
AT(glitch::core::STransformTexCoordComponent, m_offset, 0x48);

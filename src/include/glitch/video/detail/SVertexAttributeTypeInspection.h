#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

namespace glitch { namespace video { namespace detail {
// size not seen
struct SVertexAttributeTypeInspection {

    static unsigned char ValueTypeSize[32]; // 0x495b00
    struct SDefault {
        unsigned short m_type; // +0x0, E_VERTEX_ATTRIBUTE_VALUE_TYPE
        unsigned char m_count; // +0x2
    };
    static SDefault Defaults[278]; // 0x495b20
};
}}}

#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

namespace glitch { namespace video { namespace detail {
// size not seen
struct SShaderParameterTypeInspection {

    static const unsigned int Convertions[19]; // bit n: can be converted to value type n // 0x4959e0
    static unsigned char ValueTypeSize[20]; // 0x495a2c
    static int ValueTypeBaseType[19]; // 0x495980
    static unsigned char ValueTypeArraySize[20]; // 0x4959cc
};
}}}

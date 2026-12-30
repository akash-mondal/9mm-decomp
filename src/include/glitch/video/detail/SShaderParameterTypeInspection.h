#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

namespace glitch { namespace video { namespace detail {
// size not seen
struct SShaderParameterTypeInspection {

    static unsigned char Convertions[76]; // 0x4959e0
    static unsigned char ValueTypeSize[20]; // 0x495a2c
    static unsigned char ValueTypeBaseType[76]; // 0x495980
    static unsigned char ValueTypeArraySize[20]; // 0x4959cc
};
}}}

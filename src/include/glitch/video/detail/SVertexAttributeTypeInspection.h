#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

namespace glitch { namespace video { namespace detail {
// size not seen
struct SVertexAttributeTypeInspection {

    static unsigned char ValueTypeSize[32]; // 0x495b00
    static unsigned char Defaults[1112]; // 0x495b20
};
}}}

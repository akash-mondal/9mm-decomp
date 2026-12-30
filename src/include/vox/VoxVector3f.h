#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

namespace vox {
// size about 0xC (never allocated alone)
struct VoxVector3f {
    VoxVector3f() : x(0.0f), y(0.0f), z(0.0f) {}
    VoxVector3f(float x_, float y_, float z_) : x(x_), y(y_), z(z_) {}

    float x; // +0x0
    float y; // +0x4
    float z; // +0x8
};
}
SIZE_IS(vox::VoxVector3f, 0xC); // estimated
AT(vox::VoxVector3f, x, 0x0);
AT(vox::VoxVector3f, z, 0x8);

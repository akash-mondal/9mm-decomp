#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

namespace gameswf {
// size about 0x4 (never allocated alone)
struct tesselating_shape {
    virtual ~tesselating_shape() {} // slot +0x00
};
}
SIZE_IS(gameswf::tesselating_shape, 0x4); // estimated

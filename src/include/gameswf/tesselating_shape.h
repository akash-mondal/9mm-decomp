#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

namespace gameswf {
// size about 0x4 (never allocated alone)
struct tesselating_shape {
    virtual ~tesselating_shape() {} // slot +0x00
    virtual void tesselate(float, gameswf::tesselate::trapezoid_accepter *) const = 0; // slot +0x08
    virtual void tesselate_new(float, gameswf::tesselate_new::mesh_accepter *) const = 0; // slot +0x0C
};
}
SIZE_IS(gameswf::tesselating_shape, 0x4); // estimated

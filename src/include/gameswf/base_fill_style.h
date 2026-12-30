#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

namespace gameswf {
// size about 0x4 (never allocated alone)
struct base_fill_style {
    virtual ~base_fill_style() {} // slot +0x00
    virtual void apply(int, float) const = 0; // slot +0x08
};
}
SIZE_IS(gameswf::base_fill_style, 0x4); // estimated

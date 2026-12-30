#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "gameswf/image_base.h"

namespace gameswf {
// size 0x18
struct image_alpha : gameswf::image_base {
    virtual ~image_alpha(); // slot +0x00 0x430232
};
}
SIZE_IS(gameswf::image_alpha, 0x18);

#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "gameswf/image_base.h"

namespace gameswf {
// size 0x18
struct image_rgb : gameswf::image_base {
    virtual ~image_rgb(); // slot +0x00 0x4302be

    image_rgb(int, int); // 0x4300cc
};
}
SIZE_IS(gameswf::image_rgb, 0x18);

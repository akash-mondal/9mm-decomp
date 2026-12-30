#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "gameswf/image_base.h"

namespace gameswf {
// size 0x18
struct image_rgba : gameswf::image_base {
    virtual ~image_rgba(); // slot +0x00 0x430278

    image_rgba(int, int); // 0x4303b4
    void set_pixel(int, int, unsigned char, unsigned char, unsigned char, unsigned char); // 0x43015a
};
}
SIZE_IS(gameswf::image_rgba, 0x18);

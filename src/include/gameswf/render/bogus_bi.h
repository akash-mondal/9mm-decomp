#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "gameswf/bitmap_info.h"

namespace gameswf { namespace render {
// size 0xC
struct bogus_bi : gameswf::bitmap_info {
    HEADER_INLINE virtual ~bogus_bi(); // slot +0x00 0x4159d2
};
}}
SIZE_IS(gameswf::render::bogus_bi, 0xC);

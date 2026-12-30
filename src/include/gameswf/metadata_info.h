#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "gameswf/ref_counted.h"

namespace gameswf {
// size 0xC
struct metadata_info : gameswf::ref_counted {
    HEADER_INLINE virtual ~metadata_info(); // slot +0x00 0x3e6e74
};
}
SIZE_IS(gameswf::metadata_info, 0xC);

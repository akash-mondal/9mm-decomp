#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "gameswf/ref_counted.h"

namespace gameswf {
// size about 0xC (never allocated alone)
struct as_object_interface : gameswf::ref_counted {
    HEADER_INLINE virtual ~as_object_interface(); // slot +0x00 0x434f04
    virtual bool is(int) const = 0; // slot +0x08
};
}
SIZE_IS(gameswf::as_object_interface, 0xC); // estimated

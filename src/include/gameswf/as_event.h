#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "gameswf/as_object.h"

namespace gameswf {
// size 0x38
struct as_event : gameswf::as_object {
    HEADER_INLINE virtual ~as_event(); // slot +0x00 0x3d90da
    HEADER_INLINE virtual bool is(int) const; // slot +0x08 0x3d909a

    as_event(gameswf::player *); // 0x3d8f8a
};
}
SIZE_IS(gameswf::as_event, 0x38);

#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "gameswf/as_object.h"

namespace gameswf {
// size 0x38
struct as_selection : gameswf::as_object {
    HEADER_INLINE virtual ~as_selection(); // slot +0x00 0x3dea28
    HEADER_INLINE virtual bool is(int) const; // slot +0x08 0x3de9e8
};
}
SIZE_IS(gameswf::as_selection, 0x38);

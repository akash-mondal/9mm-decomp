#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "gameswf/as_event.h"

namespace gameswf {
// size 0x38
struct as_mouse_event : gameswf::as_event {
    as_mouse_event(gameswf::player *p) : gameswf::as_event(p) {}
    HEADER_INLINE virtual ~as_mouse_event(); // slot +0x00 0x3ddb1e
    HEADER_INLINE virtual bool is(int) const; // slot +0x08 0x3ddade
};
}
SIZE_IS(gameswf::as_mouse_event, 0x38);

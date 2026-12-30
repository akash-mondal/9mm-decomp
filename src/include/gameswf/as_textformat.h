#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "gameswf/as_object.h"

namespace gameswf {
// size 0x38
struct as_textformat : gameswf::as_object {
    HEADER_INLINE virtual ~as_textformat(); // slot +0x00 0x3e03ac
    HEADER_INLINE virtual bool is(int) const; // slot +0x08 0x3e036c
};
}
SIZE_IS(gameswf::as_textformat, 0x38);

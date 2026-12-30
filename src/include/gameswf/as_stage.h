#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "gameswf/as_object.h"

namespace gameswf {
// size 0x38
struct as_stage : gameswf::as_object {
    HEADER_INLINE virtual ~as_stage(); // slot +0x00 0x413d42
    HEADER_INLINE virtual bool is(int) const; // slot +0x08 0x413806
    HEADER_INLINE virtual bool get_member(const gameswf::tu_stringi &, gameswf::as_value *); // slot +0x20 0x4140c2

    HEADER_INLINE as_stage(gameswf::player *); // 0x414b8a
};
}
SIZE_IS(gameswf::as_stage, 0x38);

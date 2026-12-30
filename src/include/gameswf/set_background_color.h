#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "gameswf/execute_tag.h"
#include "gameswf/rgba.h"

namespace gameswf {
// size 0x8
struct set_background_color : gameswf::execute_tag {
    HEADER_INLINE virtual ~set_background_color(); // slot +0x00 0x402436
    HEADER_INLINE virtual void execute(gameswf::character *); // slot +0x08 0x40222e
    HEADER_INLINE virtual void execute_state(gameswf::character *); // slot +0x0C 0x402284

    gameswf::rgba m_rgba; // +0x4
};
}
SIZE_IS(gameswf::set_background_color, 0x8);
AT(gameswf::set_background_color, m_rgba, 0x4);

#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "gameswf/as_value.h"

namespace gameswf {
// size not seen
struct swf_event {

    char pad_0[8]; // +0x0
    gameswf::as_value m_as_value; // +0x8
};
}
AT(gameswf::swf_event, m_as_value, 0x8);

#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

namespace gameswf {
// size about 0x4 (never allocated alone)
struct display_object_info {

    gameswf::character *m_character; // +0x0
};
}
SIZE_IS(gameswf::display_object_info, 0x4); // estimated
AT(gameswf::display_object_info, m_character, 0x0);

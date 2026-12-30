#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

namespace gameswf {
// size about 0x4 (never allocated alone)
struct string_pointer {

    gameswf::tu_string *m_tu_string; // +0x0
};
}
SIZE_IS(gameswf::string_pointer, 0x4); // estimated
AT(gameswf::string_pointer, m_tu_string, 0x0);

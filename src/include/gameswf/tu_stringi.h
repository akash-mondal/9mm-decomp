#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "gameswf/tu_string.h"

namespace gameswf {
// size about 0x14 (never allocated alone)
struct tu_stringi {
    tu_stringi() {}
    tu_stringi(const char *str) : m_string(str) {}
    tu_stringi(const tu_string &str) : m_string(str) {}

    gameswf::tu_string m_string; // +0x0
};
}
SIZE_IS(gameswf::tu_stringi, 0x14); // estimated
AT(gameswf::tu_stringi, m_string, 0x0);

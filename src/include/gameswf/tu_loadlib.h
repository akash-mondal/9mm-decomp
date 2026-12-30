#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

namespace gameswf {
// size 0x4
struct tu_loadlib {
    tu_loadlib(const char *); // 0x435c40
    void *get_function(const char *); // 0x435c38

    int m_unk_0; // +0x0
};
}
SIZE_IS(gameswf::tu_loadlib, 0x4);
AT(gameswf::tu_loadlib, m_unk_0, 0x0);

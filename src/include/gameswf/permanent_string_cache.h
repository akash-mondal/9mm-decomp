#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

namespace gameswf {
// size about 0x4 (never allocated alone)
struct permanent_string_cache {
    HEADER_INLINE ~permanent_string_cache(); // 0x4151a0
    HEADER_INLINE gameswf::tu_string *get(const gameswf::tu_string &); // 0x4039c8
    HEADER_INLINE void clear(); // 0x415102

    int m_unk_0; // +0x0
};
}
SIZE_IS(gameswf::permanent_string_cache, 0x4); // estimated
AT(gameswf::permanent_string_cache, m_unk_0, 0x0);

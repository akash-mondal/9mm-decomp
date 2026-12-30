#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "gameswf/array.h"
#include "gameswf/membuf.h"

namespace gameswf {
// size about 0x24 (never allocated alone)
struct counted_buffer : gameswf::membuf {
    ~counted_buffer(); // 0x403340

    char pad_10[4]; // +0x10
    gameswf::array<const gameswf::tu_string *> m_unk_14; // +0x14
};
}
SIZE_IS(gameswf::counted_buffer, 0x24); // estimated
AT(gameswf::counted_buffer, m_unk_14, 0x14);

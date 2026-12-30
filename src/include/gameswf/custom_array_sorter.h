#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

namespace gameswf {
// size about 0x8 (never allocated alone)
struct custom_array_sorter {
    HEADER_INLINE bool operator()(const gameswf::as_value &, const gameswf::as_value &); // 0x3d45b4

    const gameswf::as_value *m_as_value; // +0x0
    gameswf::array<gameswf::as_value> *m_unk_4; // +0x4
};
}
SIZE_IS(gameswf::custom_array_sorter, 0x8); // estimated
AT(gameswf::custom_array_sorter, m_as_value, 0x0);
AT(gameswf::custom_array_sorter, m_unk_4, 0x4);

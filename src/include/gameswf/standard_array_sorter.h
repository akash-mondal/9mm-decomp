#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

namespace gameswf {
// size about 0x10 (never allocated alone)
struct standard_array_sorter {
    HEADER_INLINE bool operator()(const gameswf::as_value &, const gameswf::as_value &); // 0x3d4156

    char pad_0[12]; // +0x0
    int m_unk_C; // +0xC
};
}
SIZE_IS(gameswf::standard_array_sorter, 0x10); // estimated
AT(gameswf::standard_array_sorter, m_unk_C, 0xC);

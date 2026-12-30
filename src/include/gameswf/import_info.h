#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "gameswf/tu_string.h"

namespace gameswf {
// size about 0x2C (never allocated alone)
struct import_info : gameswf::tu_string {
    HEADER_INLINE import_info(const gameswf::import_info &); // 0x4085aa
    HEADER_INLINE import_info(const gameswf::tu_string &, int, const gameswf::tu_string &); // 0x4085e6
    HEADER_INLINE ~import_info(); // 0x40b12a

    int m_unk_14; // +0x14
    gameswf::tu_string m_tu_string; // +0x18
};
}
SIZE_IS(gameswf::import_info, 0x2C); // estimated
AT(gameswf::import_info, m_unk_14, 0x14);
AT(gameswf::import_info, m_tu_string, 0x18);

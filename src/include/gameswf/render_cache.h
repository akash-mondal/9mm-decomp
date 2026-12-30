#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "gameswf/array.h"
#include "gameswf/bitmap_info.h"
#include "gameswf/rgba.h"

namespace gameswf {
// size about 0x74 (never allocated alone)
struct render_cache {
    struct entry;
    // size about 0x1C (never allocated alone)
    struct entry {

        gameswf::bitmap_info *m_unk_0; // +0x0
        gameswf::rgba m_unk_4; // +0x4
        gameswf::rgba m_unk_8; // +0x8
        int m_unk_C; // +0xC
        int m_unk_10; // +0x10
        int m_unk_14; // +0x14
        int m_unk_18; // +0x18
    };
    HEADER_INLINE ~render_cache(); // 0x42bb6a
    void record(gameswf::bitmap_info *, const gameswf::vector3df *, const gameswf::vector2df *, gameswf::rgba, int, unsigned short *, int); // 0x4154f2
    HEADER_INLINE void clear(); // 0x42bade

    gameswf::render_cache::entry *m_unk_0; // +0x0
    int m_unk_4; // +0x4
    char pad_8[8]; // +0x8
    gameswf::array<gameswf::vector3df> m_unk_10; // +0x10
    gameswf::array<gameswf::vector2df> m_unk_20; // +0x20
    gameswf::array<gameswf::vertex> m_unk_30; // +0x30
    gameswf::array<gameswf::vector3df> m_unk_40; // +0x40
    gameswf::array<unsigned short> m_unk_50; // +0x50
    bool m_unk_60; // +0x60
    bool m_unk_61; // +0x61
    bool m_unk_62; // +0x62
    char pad_63[17]; // +0x63
};
}
SIZE_IS(gameswf::render_cache, 0x74); // estimated
AT(gameswf::render_cache, m_unk_0, 0x0);
AT(gameswf::render_cache, m_unk_40, 0x40);
AT(gameswf::render_cache, m_unk_62, 0x62);
SIZE_IS(gameswf::render_cache::entry, 0x1C); // estimated
AT(gameswf::render_cache::entry, m_unk_0, 0x0);
AT(gameswf::render_cache::entry, m_unk_C, 0xC);
AT(gameswf::render_cache::entry, m_unk_18, 0x18);

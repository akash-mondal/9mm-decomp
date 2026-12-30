#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "gameswf/array.h"
#include "gameswf/bitmap_info.h"
#include "gameswf/hash.h"
#include "gameswf/smart_ptr.h"

namespace gameswf {
// size 0x40
struct texture_cache {
    struct key;
    struct region;
    // size about 0x10 (never allocated alone)
    struct key {

        int m_unk_0; // +0x0
        int m_unk_4; // +0x4
        int m_unk_8; // +0x8
        int m_unk_C; // +0xC
    };
    // size about 0x10 (never allocated alone)
    struct region {

        int m_unk_0; // +0x0
        int m_unk_4; // +0x4
        int m_unk_8; // +0x8
        int m_unk_C; // +0xC
    };
    HEADER_INLINE ~texture_cache(); // 0x3f81e8
    texture_cache(int, int, int, bool); // 0x438330
    HEADER_INLINE void get_region_bounds(const gameswf::texture_cache::region *, gameswf::rect &); // 0x3f7c9c
    HEADER_INLINE int lock(); // 0x3fb6c6
    static void get_region_size_requirement(int &, int &); // 0x4380cc
    void reset(); // 0x43814a
    void subdivide_region(gameswf::texture_cache::region *, int, int); // 0x438242
    const gameswf::texture_cache::region *find_available_region(int, int); // 0x4384b2
    const gameswf::texture_cache::region *find_used_region(int, int); // 0x438580
    static void unlock_all(gameswf::player_context *); // 0x438706

    int m_unk_0; // +0x0
    int m_unk_4; // +0x4
    int m_unk_8; // +0x8
    int m_unk_C; // +0xC
    gameswf::array<gameswf::texture_cache::region> m_unk_10; // +0x10
    gameswf::array<gameswf::texture_cache::region *> m_unk_20; // +0x20
    gameswf::hash<gameswf::texture_cache::key, gameswf::texture_cache::region *, gameswf::fixed_size_hash<gameswf::texture_cache::key> > m_unk_30; // +0x30
    gameswf::smart_ptr<gameswf::bitmap_info> m_unk_34; // +0x34
    int m_unk_38; // +0x38
    int m_unk_3C; // +0x3C
};
}
SIZE_IS(gameswf::texture_cache, 0x40);
AT(gameswf::texture_cache, m_unk_0, 0x0);
AT(gameswf::texture_cache, m_unk_20, 0x20);
AT(gameswf::texture_cache, m_unk_3C, 0x3C);
SIZE_IS(gameswf::texture_cache::key, 0x10); // estimated
AT(gameswf::texture_cache::key, m_unk_0, 0x0);
AT(gameswf::texture_cache::key, m_unk_C, 0xC);
SIZE_IS(gameswf::texture_cache::region, 0x10); // estimated
AT(gameswf::texture_cache::region, m_unk_0, 0x0);
AT(gameswf::texture_cache::region, m_unk_C, 0xC);

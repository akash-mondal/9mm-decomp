#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

namespace gameswf {
// size not seen
struct filter_engine {
    struct params;
    struct raster;
    // size about 0x1C (never allocated alone)
    struct raster {

        int m_unk_0; // +0x0
        int m_unk_4; // +0x4
        int m_unk_8; // +0x8
        int m_unk_C; // +0xC
        int m_unk_10; // +0x10
        int m_unk_14; // +0x14
        int m_unk_18; // +0x18
    };
    // size about 0x3C (never allocated alone)
    struct params {

        int m_unk_0; // +0x0
        gameswf::filter_engine::raster m_unk_4; // +0x4
        gameswf::filter_engine::raster m_unk_20; // +0x20
    };
    static void apply_blur_v(gameswf::filter_engine::params &); // 0x3f6fe2
    static void apply_blur_h(gameswf::filter_engine::params &); // 0x3f72ba
    static void copy(gameswf::filter_engine::raster &, gameswf::filter_engine::raster &); // 0x3f7574
    static void apply(gameswf::filter_engine::params &); // 0x3f7a58

    static unsigned char s_instance[32]; // 0x51d5c0
};
}
SIZE_IS(gameswf::filter_engine::params, 0x3C); // estimated
AT(gameswf::filter_engine::params, m_unk_0, 0x0);
AT(gameswf::filter_engine::params, m_unk_20, 0x20);
SIZE_IS(gameswf::filter_engine::raster, 0x1C); // estimated
AT(gameswf::filter_engine::raster, m_unk_0, 0x0);
AT(gameswf::filter_engine::raster, m_unk_C, 0xC);
AT(gameswf::filter_engine::raster, m_unk_18, 0x18);

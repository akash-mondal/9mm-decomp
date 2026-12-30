#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "gameswf/array.h"

namespace gameswf {
// size 0x14
struct mesh_set {
    struct layer;
    // size about 0x20 (never allocated alone)
    struct layer {
        ~layer(); // 0x41781a

        int m_unk_0; // +0x0
        int m_unk_4; // +0x4
        char pad_8[8]; // +0x8
        gameswf::array<gameswf::line_strip *> m_unk_10; // +0x10
    };
    ~mesh_set(); // 0x41786e
    mesh_set(const gameswf::tesselate::tesselating_shape *, float); // 0x41898c
    void display(const gameswf::matrix &, const gameswf::cxform &, const gameswf::array<gameswf::fill_style> &, const gameswf::array<gameswf::line_style> &) const; // 0x417734
    void add_line_strip(int, const gameswf::point *, int); // 0x417936
    void expand_styles_to_include(int); // 0x41799a
    void set_tri_strip(int, const gameswf::point *, int); // 0x417a3e
    void output_cached_data(gameswf::tu_file *); // 0x418274
    void input_cached_data(gameswf::tu_file *); // 0x418500

    float m_unk_0; // +0x0
    gameswf::array<gameswf::mesh_set::layer> m_unk_4; // +0x4
};
}
SIZE_IS(gameswf::mesh_set, 0x14);
AT(gameswf::mesh_set, m_unk_0, 0x0);
AT(gameswf::mesh_set, m_unk_4, 0x4);
SIZE_IS(gameswf::mesh_set::layer, 0x20); // estimated
AT(gameswf::mesh_set::layer, m_unk_0, 0x0);
AT(gameswf::mesh_set::layer, m_unk_10, 0x10);

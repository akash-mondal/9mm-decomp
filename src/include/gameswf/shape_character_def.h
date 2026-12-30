#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "gameswf/array.h"
#include "gameswf/character_def.h"
#include "gameswf/fill_style.h"
#include "gameswf/line_style.h"
#include "gameswf/path.h"
#include "gameswf/rect.h"
#include "gameswf/tesselate/tesselating_shape.h"

namespace gameswf {
// size 0x88
struct shape_character_def : gameswf::character_def, gameswf::tesselate::tesselating_shape {
    virtual ~shape_character_def(); // slot +0x00 0x418d96
    virtual void display(gameswf::character *); // slot +0x0C 0x418ca8
    virtual bool point_test_local(float, float); // slot +0x10 0x417d72
    virtual void get_bound(gameswf::rect *); // slot +0x14 0x4177f8
    virtual gameswf::character *create_character_instance(gameswf::character *, int); // slot +0x18 0x418144
    virtual void output_cached_data(gameswf::tu_file *, const gameswf::cache_options &); // slot +0x1C 0x4183c2
    virtual void input_cached_data(gameswf::tu_file *); // slot +0x20 0x418716
    virtual void tesselate(float, gameswf::tesselate::trapezoid_accepter *) const; // slot +0x2C 0x418826
    virtual void tesselate_new(float, gameswf::tesselate_new::mesh_accepter *) const; // slot +0x30 0x418916

    shape_character_def(gameswf::player *); // 0x41809c
    void flush_cache(); // 0x41805e
    void display(const gameswf::matrix &, const gameswf::cxform &, float, const gameswf::array<gameswf::fill_style> &, const gameswf::array<gameswf::line_style> &) const; // 0x418b5e
    gameswf::shape_character_def &operator=(const gameswf::shape_character_def &); // 0x418e14
    void read(gameswf::stream *, int, bool, gameswf::movie_definition_sub *); // 0x418ef8

    gameswf::array<gameswf::fill_style> m_unk_24; // +0x24
    gameswf::array<gameswf::line_style> m_unk_34; // +0x34
    gameswf::array<gameswf::path> m_unk_44; // +0x44
    gameswf::rect m_unk_54; // +0x54
    gameswf::rect m_unk_64; // +0x64
    bool m_unk_74; // +0x74
    bool m_unk_75; // +0x75
    gameswf::array<gameswf::mesh_set *> m_unk_78; // +0x78
};
}
SIZE_IS(gameswf::shape_character_def, 0x88);
AT(gameswf::shape_character_def, m_unk_24, 0x24);
AT(gameswf::shape_character_def, m_unk_64, 0x64);
AT(gameswf::shape_character_def, m_unk_78, 0x78);

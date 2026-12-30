#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

namespace gameswf {
// size about 0x18 (never allocated alone)
struct matrix {
    void concatenate(const gameswf::matrix &); // 0x6cb92
    void transform_by_inverse(gameswf::point *, const gameswf::point &) const; // 0x40338e
    float get_max_scale() const; // 0x42b822
    float get_rotation() const; // 0x42db5a
    void set_scale_rotation(float, float, float); // 0x42dde4
    void set_lerp(const gameswf::matrix &, const gameswf::matrix &, float); // 0x42e320
    void transform(gameswf::rect *) const; // 0x42e65e
    void set_inverse(const gameswf::matrix &); // 0x42e7c6
    void read(gameswf::stream *); // 0x42e98a

    static unsigned char identity[32]; // 0x5990e0

    float m_unk_0; // +0x0
    gameswf::tu_string *m_unk_4; // +0x4
    gameswf::as_property *m_unk_8; // +0x8
    float m_unk_C; // +0xC
    gameswf::tu_string *m_unk_10; // +0x10
    gameswf::as_property *m_unk_14; // +0x14
};
}
SIZE_IS(gameswf::matrix, 0x18); // estimated
AT(gameswf::matrix, m_unk_0, 0x0);
AT(gameswf::matrix, m_unk_C, 0xC);
AT(gameswf::matrix, m_unk_14, 0x14);

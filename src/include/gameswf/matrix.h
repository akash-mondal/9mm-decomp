#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

namespace gameswf {
// size about 0x18 (never allocated alone)
struct matrix {
    matrix() { set_identity(); }
    void set_identity()
    {
        memset(this, 0, sizeof(*this));
        m_unk_0 = 1.0f;
        m_unk_10 = 1.0f;
    }

    template<typename Result, typename Point> FORCE_INLINE void transform(Result *result, const Point &p) const
    {
        result->m_unk_0 = m_unk_0 * p.m_unk_0 + m_unk_4 * p.m_unk_4 + m_unk_8;
        result->m_unk_4 = m_unk_C * p.m_unk_0 + m_unk_10 * p.m_unk_4 + m_unk_14;
    }

    HEADER_INLINE void concatenate(const gameswf::matrix &); // 0x6cb92
    HEADER_INLINE void transform_by_inverse(gameswf::point *, const gameswf::point &) const; // 0x40338e
    HEADER_INLINE float get_max_scale() const; // 0x42b822
    float get_rotation() const; // 0x42db5a
    void set_scale_rotation(float, float, float); // 0x42dde4
    void set_lerp(const gameswf::matrix &, const gameswf::matrix &, float); // 0x42e320
    void transform(gameswf::rect *) const; // 0x42e65e
    void set_inverse(const gameswf::matrix &); // 0x42e7c6
    void read(gameswf::stream *); // 0x42e98a

    static gameswf::matrix identity; // 0x5990e0

    float m_unk_0; // +0x0
    float m_unk_4; // +0x4
    float m_unk_8; // +0x8
    float m_unk_C; // +0xC
    float m_unk_10; // +0x10
    float m_unk_14; // +0x14
};
}
SIZE_IS(gameswf::matrix, 0x18); // estimated
AT(gameswf::matrix, m_unk_0, 0x0);
AT(gameswf::matrix, m_unk_C, 0xC);
AT(gameswf::matrix, m_unk_14, 0x14);

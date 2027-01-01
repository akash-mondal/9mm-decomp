#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "gameswf/point.h"
#include "gameswf/swap.h"

namespace gameswf { namespace tesselate {
// size about 0x1C (never allocated alone)
struct fill_segment {
    FORCE_INLINE fill_segment() {}
    FORCE_INLINE fill_segment(const gameswf::point &a, const gameswf::point &b, int left_style, int right_style, int line_style)
        : m_begin(a), m_end(b), m_left_style(left_style), m_right_style(right_style), m_line_style(line_style)
    {
        // the segment always points towards positive y
        if (m_begin.m_unk_4 > m_end.m_unk_4)
            flip();
    }
    FORCE_INLINE void flip()
    {
        swap(&m_begin, &m_end);
        swap(&m_left_style, &m_right_style);
    }
    FORCE_INLINE float get_height() const { return m_end.m_unk_4 - m_begin.m_unk_4; }

    gameswf::point m_begin; // +0x0
    gameswf::point m_end; // +0x8
    int m_left_style; // +0x10
    int m_right_style; // +0x14
    int m_line_style; // +0x18
};
}}
SIZE_IS(gameswf::tesselate::fill_segment, 0x1C); // estimated
AT(gameswf::tesselate::fill_segment, m_begin, 0x0);
AT(gameswf::tesselate::fill_segment, m_end, 0x8);
AT(gameswf::tesselate::fill_segment, m_line_style, 0x18);

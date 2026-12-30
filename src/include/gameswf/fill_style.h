#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "gameswf/array.h"
#include "gameswf/base_fill_style.h"
#include "gameswf/bitmap_character_def.h"
#include "gameswf/bitmap_info.h"
#include "gameswf/gradient_record.h"
#include "gameswf/matrix.h"
#include "gameswf/rgba.h"
#include "gameswf/smart_ptr.h"

namespace gameswf {
// size about 0x54 (never allocated alone)
struct fill_style : gameswf::base_fill_style {
    virtual ~fill_style(); // slot +0x00 0x421700
    virtual void apply(int, float) const; // slot +0x08 0x421602

    fill_style(); // 0x421df2
    HEADER_INLINE fill_style(const gameswf::fill_style &); // 0x42b90e
    HEADER_INLINE gameswf::fill_style &operator=(const gameswf::fill_style &); // 0x41a470
    gameswf::rgba sample_gradient(int) const; // 0x4211fe
    gameswf::render::bogus_bi *create_gradient_bitmap() const; // 0x4212f4
    void set_lerp(const gameswf::fill_style &, const gameswf::fill_style &, float); // 0x4214bc
    void read(gameswf::stream *, int, gameswf::movie_definition_sub *); // 0x42178e

    int m_unk_4; // +0x4
    gameswf::rgba m_rgba; // +0x8
    gameswf::matrix m_unk_C; // +0xC
    gameswf::array<gameswf::gradient_record> m_unk_24; // +0x24
    gameswf::smart_ptr<gameswf::bitmap_info> m_unk_34; // +0x34
    gameswf::smart_ptr<gameswf::bitmap_character_def> m_unk_38; // +0x38
    gameswf::matrix m_unk_3C; // +0x3C
};
}
SIZE_IS(gameswf::fill_style, 0x54); // estimated
AT(gameswf::fill_style, m_unk_4, 0x4);
AT(gameswf::fill_style, m_unk_24, 0x24);
AT(gameswf::fill_style, m_unk_3C, 0x3C);

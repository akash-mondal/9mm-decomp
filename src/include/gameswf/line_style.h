#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "gameswf/base_line_style.h"
#include "gameswf/fill_style.h"
#include "gameswf/rgba.h"

namespace gameswf {
// size about 0x6C (never allocated alone)
struct line_style : gameswf::base_line_style {
    HEADER_INLINE virtual ~line_style(); // slot +0x00 0x42b804
    virtual void apply(float) const; // slot +0x08 0x4211a2

    HEADER_INLINE line_style(const gameswf::line_style &); // 0x4067e6
    line_style(); // 0x421e88
    HEADER_INLINE gameswf::line_style &operator=(const gameswf::line_style &); // 0x41a544
    void read(gameswf::stream *, int, gameswf::movie_definition_sub *); // 0x421cac

    unsigned short m_unk_4; // +0x4
    gameswf::rgba m_rgba; // +0x6
    gameswf::fill_style m_fill_style; // +0xC
    bool m_unk_60; // +0x60
    unsigned char m_unk_61; // +0x61
    bool m_unk_62; // +0x62
    bool m_unk_63; // +0x63
    bool m_unk_64; // +0x64
    bool m_unk_65; // +0x65
    bool m_unk_66; // +0x66
    bool m_unk_67; // +0x67
    unsigned short m_unk_68; // +0x68
    char pad_6A[2]; // +0x6A
};
}
SIZE_IS(gameswf::line_style, 0x6C); // estimated
AT(gameswf::line_style, m_unk_4, 0x4);
AT(gameswf::line_style, m_unk_63, 0x63);
AT(gameswf::line_style, m_unk_68, 0x68);

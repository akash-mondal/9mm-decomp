#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "gameswf/array.h"
#include "gameswf/glyph.h"
#include "gameswf/rgba.h"
#include "gameswf/smart_ptr.h"

namespace gameswf {
// size about 0x30 (never allocated alone)
struct text_glyph_record {
    HEADER_INLINE text_glyph_record(const gameswf::text_glyph_record &); // 0x42bdf4
    HEADER_INLINE ~text_glyph_record(); // 0x42bf74
    HEADER_INLINE void read(gameswf::stream *, int, int, int); // 0x42befe

    int m_unk_0; // +0x0
    gameswf::smart_ptr<gameswf::font> m_ref_counted; // +0x4
    gameswf::rgba m_unk_8; // +0x8
    bool m_unk_C; // +0xC
    float m_unk_10; // +0x10
    float m_unk_14; // +0x14
    float m_unk_18; // +0x18
    bool m_unk_1C; // +0x1C
    bool m_unk_1D; // +0x1D
    bool m_unk_1E; // +0x1E
    gameswf::array<gameswf::glyph> m_unk_20; // +0x20
};
}
SIZE_IS(gameswf::text_glyph_record, 0x30); // estimated
AT(gameswf::text_glyph_record, m_unk_0, 0x0);
AT(gameswf::text_glyph_record, m_unk_14, 0x14);
AT(gameswf::text_glyph_record, m_unk_20, 0x20);

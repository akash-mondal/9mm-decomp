#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "gameswf/array.h"
#include "gameswf/ref_counted.h"

namespace gameswf {
// size 0x2C
struct player_context : gameswf::ref_counted {
    virtual ~player_context(); // slot +0x00 0x40e462

    player_context(); // 0x40e90e

    gameswf::glyph_provider *m_glyph_provider; // +0xC
    gameswf::default_bitmap_glyph_provider *m_default_bitmap_glyph_provider; // +0x10
    gameswf::array<gameswf::player *> m_unk_14; // +0x14
    int m_unk_24; // +0x24
    void *m_unk_28; // +0x28, the video driver
};
}
SIZE_IS(gameswf::player_context, 0x2C);
AT(gameswf::player_context, m_glyph_provider, 0xC);
AT(gameswf::player_context, m_unk_14, 0x14);
AT(gameswf::player_context, m_unk_28, 0x28);

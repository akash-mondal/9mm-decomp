#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "gameswf/font.h"
#include "gameswf/smart_ptr.h"

namespace gameswf {
// size about 0x20 (never allocated alone)
struct text_style {
    text_style(); // 0x42b3c0
    void resolve_font(gameswf::movie_definition_sub *); // 0x42b444

    int m_unk_0; // +0x0
    gameswf::smart_ptr<gameswf::font> m_unk_4; // +0x4
    unsigned char m_unk_8; // +0x8
    unsigned char m_unk_9; // +0x9
    unsigned char m_unk_A; // +0xA
    unsigned char m_unk_B; // +0xB
    bool m_unk_C; // +0xC
    int m_unk_10; // +0x10
    int m_unk_14; // +0x14
    float m_unk_18; // +0x18
    bool m_unk_1C; // +0x1C
    bool m_unk_1D; // +0x1D
    bool m_unk_1E; // +0x1E
    char pad_1F[1]; // +0x1F
};
}
SIZE_IS(gameswf::text_style, 0x20); // estimated
AT(gameswf::text_style, m_unk_0, 0x0);
AT(gameswf::text_style, m_unk_C, 0xC);
AT(gameswf::text_style, m_unk_1E, 0x1E);

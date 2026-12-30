#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "gameswf/array.h"
#include "gameswf/character_def.h"
#include "gameswf/matrix.h"
#include "gameswf/rect.h"
#include "gameswf/text_glyph_record.h"

namespace gameswf {
// size 0x6C
struct text_character_def : gameswf::character_def {
    HEADER_INLINE virtual ~text_character_def(); // slot +0x00 0x42c076
    virtual void display(gameswf::character *); // slot +0x0C 0x42611a
    virtual void get_bound(gameswf::rect *); // slot +0x14 0x4240f6
    virtual void csm_textsetting(gameswf::stream *, int); // slot +0x24 0x4241f8

    text_character_def(gameswf::player *, gameswf::movie_definition_sub *); // 0x4250ba
    void read(gameswf::stream *, int, gameswf::movie_definition_sub *); // 0x424a8c

    gameswf::movie_definition_sub *m_movie_definition_sub; // +0x20
    gameswf::rect m_rect; // +0x24
    gameswf::matrix m_matrix; // +0x34
    gameswf::array<gameswf::text_glyph_record> m_unk_4C; // +0x4C
    bool m_unk_5C; // +0x5C
    int m_unk_60; // +0x60
    float m_unk_64; // +0x64
    float m_unk_68; // +0x68
};
}
SIZE_IS(gameswf::text_character_def, 0x6C);
AT(gameswf::text_character_def, m_movie_definition_sub, 0x20);
AT(gameswf::text_character_def, m_unk_5C, 0x5C);
AT(gameswf::text_character_def, m_unk_68, 0x68);

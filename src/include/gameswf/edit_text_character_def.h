#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "gameswf/character_def.h"
#include "gameswf/rect.h"
#include "gameswf/rgba.h"
#include "gameswf/tu_string.h"

namespace gameswf {
// size 0xA0
struct edit_text_character_def : gameswf::character_def {
    virtual ~edit_text_character_def(); // slot +0x00 0x427926
    HEADER_INLINE virtual void get_bound(gameswf::rect *); // slot +0x14 0x42aaba
    virtual gameswf::character *create_character_instance(gameswf::character *, int); // slot +0x18 0x427898
    virtual void csm_textsetting(gameswf::stream *, int); // slot +0x24 0x424180

    edit_text_character_def(gameswf::player *, gameswf::movie_definition_sub *); // 0x4246e8
    edit_text_character_def(gameswf::player *, int, int); // 0x4247cc
    void read(gameswf::stream *, int, gameswf::movie_definition_sub *); // 0x42431c

    gameswf::movie_definition_sub *m_movie_definition_sub; // +0x20
    gameswf::rect m_rect; // +0x24
    gameswf::tu_string m_unk_34; // +0x34
    bool m_unk_48; // +0x48
    bool m_unk_49; // +0x49
    bool m_unk_4A; // +0x4A
    bool m_unk_4B; // +0x4B
    bool m_unk_4C; // +0x4C
    bool m_unk_4D; // +0x4D
    bool m_unk_4E; // +0x4E
    bool m_unk_4F; // +0x4F
    bool m_unk_50; // +0x50
    int m_unk_54; // +0x54
    gameswf::font *m_font; // +0x58
    float m_unk_5C; // +0x5C
    gameswf::rgba m_rgba; // +0x60
    int m_unk_64; // +0x64
    int m_unk_68; // +0x68
    float m_unk_6C; // +0x6C
    float m_unk_70; // +0x70
    float m_unk_74; // +0x74
    float m_unk_78; // +0x78
    gameswf::tu_string m_unk_7C; // +0x7C
    bool m_unk_90; // +0x90
    int m_unk_94; // +0x94
    float m_unk_98; // +0x98
    float m_unk_9C; // +0x9C
};
}
SIZE_IS(gameswf::edit_text_character_def, 0xA0);
AT(gameswf::edit_text_character_def, m_movie_definition_sub, 0x20);
AT(gameswf::edit_text_character_def, m_font, 0x58);
AT(gameswf::edit_text_character_def, m_unk_9C, 0x9C);

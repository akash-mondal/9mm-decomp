#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "gameswf/array.h"
#include "gameswf/button_action.h"
#include "gameswf/button_record.h"
#include "gameswf/character_def.h"
#include "gameswf/sound_sample.h"

namespace gameswf {
// size 0x48
struct button_character_definition : gameswf::character_def {
    struct button_sound_def;
    struct sound_info;
    struct button_sound_info;
    // size about 0x24 (never allocated alone)
    struct sound_info {
        void read(gameswf::stream *); // 0x3f0db6

        bool m_unk_0; // +0x0
        bool m_unk_1; // +0x1
        bool m_unk_2; // +0x2
        bool m_unk_3; // +0x3
        bool m_unk_4; // +0x4
        bool m_unk_5; // +0x5
        int m_unk_8; // +0x8
        int m_unk_C; // +0xC
        unsigned short m_unk_10; // +0x10
        gameswf::array<gameswf::sound_envelope> m_unk_14; // +0x14
    };
    struct button_sound_info {
        unsigned short m_sound_id; // +0x0
        char pad_2[2]; // +0x2
        gameswf::sound_sample *m_sam; // +0x4
        sound_info m_sound_style; // +0x8
    };
    struct button_sound_def {
        button_sound_info m_button_sounds[4]; // +0x0
    };

    virtual ~button_character_definition(); // slot +0x00 0x3f119c
    virtual gameswf::character *create_character_instance(gameswf::character *, int); // slot +0x18 0x3f14a6

    button_character_definition(gameswf::player *); // 0x3f10f8
    void read(gameswf::stream *, int, gameswf::movie_definition_sub *); // 0x3f11e4

    bool m_unk_20; // +0x20
    gameswf::array<gameswf::button_record> m_unk_24; // +0x24
    gameswf::array<gameswf::button_action> m_unk_34; // +0x34
    button_sound_def *m_as_object; // +0x44
};
}
SIZE_IS(gameswf::button_character_definition, 0x48);
AT(gameswf::button_character_definition, m_unk_20, 0x20);
AT(gameswf::button_character_definition, m_as_object, 0x44);
SIZE_IS(gameswf::button_character_definition::button_sound_info, 0x2c);
SIZE_IS(gameswf::button_character_definition::button_sound_def, 0xb0);
SIZE_IS(gameswf::button_character_definition::sound_info, 0x24); // estimated
AT(gameswf::button_character_definition::sound_info, m_unk_0, 0x0);
AT(gameswf::button_character_definition::sound_info, m_unk_5, 0x5);
AT(gameswf::button_character_definition::sound_info, m_unk_14, 0x14);

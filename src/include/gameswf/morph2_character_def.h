#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "gameswf/shape_character_def.h"

namespace gameswf {
// size 0xA4
struct morph2_character_def : gameswf::shape_character_def {
    virtual ~morph2_character_def(); // slot +0x00 0x404a84
    virtual void display(gameswf::character *); // slot +0x0C 0x404b80

    morph2_character_def(gameswf::player *); // 0x404ad8
    void read(gameswf::stream *, int, bool, gameswf::movie_definition_sub *); // 0x40507c

    gameswf::shape_character_def *m_unk_88; // +0x88
    gameswf::shape_character_def *m_unk_8C; // +0x8C
    int m_unk_90; // +0x90
    int m_unk_94; // +0x94
    int m_unk_98; // +0x98
    float m_unk_9C; // +0x9C
    gameswf::mesh_set *m_mesh_set; // +0xA0
};
}
SIZE_IS(gameswf::morph2_character_def, 0xA4);
AT(gameswf::morph2_character_def, m_unk_88, 0x88);
AT(gameswf::morph2_character_def, m_unk_94, 0x94);
AT(gameswf::morph2_character_def, m_mesh_set, 0xA0);

#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "gameswf/character.h"

namespace gameswf {
// size 0xA4
struct generic_character : gameswf::character {
    virtual ~generic_character(); // slot +0x00 0x40402e
    virtual bool is(int) const; // slot +0x08 0x40217c
    virtual gameswf::character *get_topmost_mouse_entity(float, float); // slot +0x68 0x4034b6
    virtual bool hit_test(float, float); // slot +0x6C 0x40219e
    virtual void display(); // slot +0x120 0x40341e
    virtual gameswf::character_def *get_character_def(); // slot +0x130 0x4022d6

    generic_character(gameswf::player *, gameswf::character_def *, gameswf::character *, int); // 0x413cbe

    gameswf::character_def *m_character_def; // +0xA0
};
}
SIZE_IS(gameswf::generic_character, 0xA4);
AT(gameswf::generic_character, m_character_def, 0xA0);

#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "gameswf/character.h"

namespace gameswf {
// size 0xA4
struct generic_character : gameswf::character {
    HEADER_INLINE virtual ~generic_character(); // slot +0x00 0x40402e
    HEADER_INLINE virtual bool is(int) const; // slot +0x08 0x40217c
    HEADER_INLINE virtual gameswf::character *get_topmost_mouse_entity(float, float); // slot +0x68 0x4034b6
    HEADER_INLINE virtual bool hit_test(float, float); // slot +0x6C 0x40219e
    HEADER_INLINE virtual void display(); // slot +0x120 0x40341e
    HEADER_INLINE virtual gameswf::character_def *get_character_def(); // slot +0x130 0x4022d6

    HEADER_INLINE generic_character(gameswf::player *, gameswf::character_def *, gameswf::character *, int); // 0x413cbe

    gameswf::character_def *m_character_def; // +0xA0
};
}
SIZE_IS(gameswf::generic_character, 0xA4);
AT(gameswf::generic_character, m_character_def, 0xA0);

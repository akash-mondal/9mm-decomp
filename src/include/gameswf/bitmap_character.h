#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "gameswf/bitmap_character_def.h"
#include "gameswf/rect.h"

namespace gameswf {
// size 0x34
struct bitmap_character : gameswf::bitmap_character_def {
    HEADER_INLINE virtual ~bitmap_character(); // slot +0x00 0x435388
    HEADER_INLINE virtual bool is(int) const; // slot +0x08 0x435028
    HEADER_INLINE virtual void display(gameswf::character *); // slot +0x0C 0x434e08
    HEADER_INLINE virtual bool point_test_local(float, float); // slot +0x10 0x434398
    HEADER_INLINE virtual void get_bound(gameswf::rect *); // slot +0x14 0x4343d4
    HEADER_INLINE virtual gameswf::bitmap_info *get_bitmap_info(); // slot +0x2C 0x43501c

    HEADER_INLINE bitmap_character(gameswf::player *, gameswf::bitmap_info *, gameswf::rect *); // 0x43521c

    gameswf::bitmap_info *m_bitmap_info; // +0x20
    gameswf::rect m_rect; // +0x24
};
}
SIZE_IS(gameswf::bitmap_character, 0x34);
AT(gameswf::bitmap_character, m_bitmap_info, 0x20);
AT(gameswf::bitmap_character, m_rect, 0x24);

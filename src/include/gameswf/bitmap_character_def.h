#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "gameswf/character_def.h"

namespace gameswf {
// size about 0x20 (never allocated alone)
struct bitmap_character_def : gameswf::character_def {
    FORCE_INLINE bitmap_character_def(gameswf::player *p) : gameswf::character_def(p) {}
    HEADER_INLINE virtual ~bitmap_character_def(); // slot +0x00 0x43533e
    virtual gameswf::bitmap_info *get_bitmap_info() = 0; // slot +0x2C
};
}
SIZE_IS(gameswf::bitmap_character_def, 0x20); // estimated

#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "gameswf/array.h"
#include "gameswf/edit_text_character.h"

namespace gameswf {
// size about 0x10 (never allocated alone)
struct html_reader {
    HEADER_INLINE int parse_tag(gameswf::stringi_hash<gameswf::tu_string> &, const char *); // 0x42c5ce
    HEADER_INLINE void parse(gameswf::edit_text_character *); // 0x42c8c4

    gameswf::array<gameswf::edit_text_character::text_attributes> m_unk_0; // +0x0 open tags
};
}
SIZE_IS(gameswf::html_reader, 0x10); // estimated
AT(gameswf::html_reader, m_unk_0, 0x0);

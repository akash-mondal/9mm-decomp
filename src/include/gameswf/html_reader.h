#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

namespace gameswf {
// size about 0x8 (never allocated alone)
struct html_reader {
    HEADER_INLINE int parse_tag(gameswf::stringi_hash<gameswf::tu_string> &, const char *); // 0x42c5ce
    HEADER_INLINE int parse(gameswf::edit_text_character *); // 0x42c8c4

    int m_unk_0; // +0x0
    int m_unk_4; // +0x4
};
}
SIZE_IS(gameswf::html_reader, 0x8); // estimated
AT(gameswf::html_reader, m_unk_0, 0x0);
AT(gameswf::html_reader, m_unk_4, 0x4);

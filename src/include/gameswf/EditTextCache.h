#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

namespace gameswf {
// size about 0x1C (never allocated alone)
struct EditTextCache {
    HEADER_INLINE int GetBtnCache(const gameswf::tu_string &) const; // 0x42bc54

    char pad_0[24]; // +0x0
    std::_Rb_tree_node<std::pair<const gameswf::tu_string, gameswf::tu_string> > *m_unk_18; // +0x18
};
}
SIZE_IS(gameswf::EditTextCache, 0x1C); // estimated
AT(gameswf::EditTextCache, m_unk_18, 0x18);

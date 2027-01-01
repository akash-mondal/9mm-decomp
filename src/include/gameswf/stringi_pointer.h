#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

namespace gameswf {
// size about 0x4 (never allocated alone)
struct stringi_pointer {
    FORCE_INLINE stringi_pointer() {}
    FORCE_INLINE stringi_pointer(const gameswf::tu_string *name) : m_tu_string(const_cast<gameswf::tu_string *>(name)) {}
    HEADER_INLINE int operator==(const gameswf::stringi_pointer &) const; // 0x3d9a4c

    gameswf::tu_string *m_tu_string; // +0x0
};
}
SIZE_IS(gameswf::stringi_pointer, 0x4); // estimated
AT(gameswf::stringi_pointer, m_tu_string, 0x0);

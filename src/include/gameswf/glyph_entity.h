#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

namespace gameswf {
// size about 0x4 (never allocated alone)
struct glyph_entity {

    gameswf::ref_counted *m_ref_counted; // +0x0
};
}
SIZE_IS(gameswf::glyph_entity, 0x4); // estimated
AT(gameswf::glyph_entity, m_ref_counted, 0x0);

#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

namespace gameswf {
// size about 0x4 (never allocated alone)
struct base_fill_style {

    int m_unk_0; // +0x0
};
}
SIZE_IS(gameswf::base_fill_style, 0x4); // estimated
AT(gameswf::base_fill_style, m_unk_0, 0x0);

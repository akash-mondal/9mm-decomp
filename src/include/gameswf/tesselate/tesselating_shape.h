#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

namespace gameswf { namespace tesselate {
// size about 0x4 (never allocated alone)
struct tesselating_shape {

    int m_unk_0; // +0x0
};
}}
SIZE_IS(gameswf::tesselate::tesselating_shape, 0x4); // estimated
AT(gameswf::tesselate::tesselating_shape, m_unk_0, 0x0);

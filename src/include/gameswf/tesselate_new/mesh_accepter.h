#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

namespace gameswf { namespace tesselate_new {
// size about 0x4 (never allocated alone)
struct mesh_accepter {

    int m_unk_0; // +0x0
};
}}
SIZE_IS(gameswf::tesselate_new::mesh_accepter, 0x4); // estimated
AT(gameswf::tesselate_new::mesh_accepter, m_unk_0, 0x0);

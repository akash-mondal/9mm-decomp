#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

namespace gameswf {
// size about 0x4 (never allocated alone)
struct as_standard_member {

    int m_unk_0; // +0x0
};
}
SIZE_IS(gameswf::as_standard_member, 0x4); // estimated
AT(gameswf::as_standard_member, m_unk_0, 0x0);

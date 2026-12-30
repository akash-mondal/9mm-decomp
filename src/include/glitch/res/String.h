#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

namespace glitch { namespace res {
// size about 0x4 (never allocated alone)
struct String {

    const char *m_unk_0; // +0x0
};
}}
SIZE_IS(glitch::res::String, 0x4); // estimated
AT(glitch::res::String, m_unk_0, 0x0);

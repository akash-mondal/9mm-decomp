#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

namespace glitch { namespace collada {
// size about 0x4 (never allocated alone)
struct SEffect {

    const char *m_unk_0; // +0x0
};
}}
SIZE_IS(glitch::collada::SEffect, 0x4); // estimated
AT(glitch::collada::SEffect, m_unk_0, 0x0);

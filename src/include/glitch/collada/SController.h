#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

namespace glitch { namespace collada {
// size about 0xC (never allocated alone)
struct SController {

    int m_unk_0; // +0x0
    int m_unk_4; // +0x4
    int m_unk_8; // +0x8
};
}}
SIZE_IS(glitch::collada::SController, 0xC); // estimated
AT(glitch::collada::SController, m_unk_0, 0x0);
AT(glitch::collada::SController, m_unk_8, 0x8);

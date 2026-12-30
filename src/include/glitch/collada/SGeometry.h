#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

namespace glitch { namespace collada {
// size about 0x10 (never allocated alone)
struct SGeometry {

    const char *m_unk_0; // +0x0
    char pad_4[4]; // +0x4
    int m_unk_8; // +0x8
    glitch::collada::SMesh *m_mesh; // +0xC
};
}}
SIZE_IS(glitch::collada::SGeometry, 0x10); // estimated
AT(glitch::collada::SGeometry, m_unk_0, 0x0);
AT(glitch::collada::SGeometry, m_mesh, 0xC);

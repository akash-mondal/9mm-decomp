#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

namespace glitch { namespace collada {
// size about 0x14 (never allocated alone)
struct SInstanceGeometry {

    const char *m_unk_0; // +0x0
    const char *m_unk_4; // +0x4
    char pad_8[4]; // +0x8
    int m_unk_C; // +0xC
    glitch::collada::SInstanceMaterial *m_instanceMaterial; // +0x10
};
}}
SIZE_IS(glitch::collada::SInstanceGeometry, 0x14); // estimated
AT(glitch::collada::SInstanceGeometry, m_unk_0, 0x0);
AT(glitch::collada::SInstanceGeometry, m_instanceMaterial, 0x10);

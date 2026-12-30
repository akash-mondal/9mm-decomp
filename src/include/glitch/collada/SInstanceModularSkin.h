#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/collada/SMatrix.h"

namespace glitch { namespace collada {
// size about 0x74 (never allocated alone)
struct SInstanceModularSkin {

    int m_unk_0; // +0x0
    int m_unk_4; // +0x4
    int m_unk_8; // +0x8
    char pad_C[4]; // +0xC
    glitch::collada::SMatrix m_matrix; // +0x10
};
}}
SIZE_IS(glitch::collada::SInstanceModularSkin, 0x74); // estimated
AT(glitch::collada::SInstanceModularSkin, m_unk_0, 0x0);
AT(glitch::collada::SInstanceModularSkin, m_matrix, 0x10);

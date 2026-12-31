#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/collada/SMatrix.h"

namespace glitch { namespace collada {
// size about 0x74 (never allocated alone)
struct SInstanceModularSkin {
    // size 0x8
    struct SModule {
        int m_unk_0; // +0x0
        glitch::collada::SInstanceController *m_unk_4; // +0x4
    };
    // size 0x10
    struct SCategory {
        const char *m_name; // +0x0
        const char *m_defaultModule; // +0x4
        int m_moduleCount; // +0x8
        glitch::collada::SInstanceModularSkin::SModule *m_modules; // +0xC
    };

    int m_unk_0; // +0x0, the number of categories
    glitch::collada::SInstanceModularSkin::SCategory *m_unk_4; // +0x4
    int m_unk_8; // +0x8
    char pad_C[4]; // +0xC
    glitch::collada::SMatrix m_matrix; // +0x10
    char pad_50[0x24]; // +0x50
};
}}
SIZE_IS(glitch::collada::SInstanceModularSkin, 0x74); // estimated
AT(glitch::collada::SInstanceModularSkin, m_unk_0, 0x0);
AT(glitch::collada::SInstanceModularSkin, m_matrix, 0x10);

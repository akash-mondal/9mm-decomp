#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

namespace glitch { namespace collada {
// size about 0xC (never allocated alone)
struct SController {
    struct SMorph {
        // an index in the file, replaced by the address after loading
        union SGeometryReference {
            unsigned int m_index;
            glitch::collada::SGeometry *m_geometry;
        };
        const char *m_unk_0; // +0x0, the mesh that is changed, starts with #
        int m_isRelative; // +0x4
        char pad_8[8]; // +0x8
        int m_targetCount; // +0x10
        SGeometryReference *m_targets; // +0x14
        char pad_18[4]; // +0x18
        float *m_weights; // +0x1C
    };

    int m_unk_0; // +0x0
    const char *m_unk_4; // +0x4
    union { int m_unk_8; const SMorph *m_morph; glitch::collada::SSkin *m_skin; }; // +0x8
};
}}
SIZE_IS(glitch::collada::SController, 0xC); // estimated
AT(glitch::collada::SController, m_unk_0, 0x0);
AT(glitch::collada::SController, m_unk_8, 0x8);

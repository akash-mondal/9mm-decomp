#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

namespace glitch { namespace collada {
// size about 0x3C (never allocated alone)
struct SInstanceMaterial {
    // which vertex stream feeds which attribute of one render pass
    struct SPassBinding {
        const char *m_unk_0; // +0x0
        unsigned int m_attributeCount; // +0x4
        const unsigned char *m_attributes; // +0x8
    };
    struct STechniqueBinding {
        const char *m_name; // +0x0
        int m_passCount; // +0x4
        SPassBinding *m_passes; // +0x8
    };
    struct SProfileBinding {
        int m_techniqueCount; // +0x0
        STechniqueBinding *m_techniques; // +0x4
    };

    const char *m_unk_0; // +0x0
    const char *m_unk_4; // +0x4
    int m_unk_8; // +0x8
    char pad_C[8]; // +0xC
    SProfileBinding m_profileBindings[4]; // +0x14
    boost::intrusive_ptr<glitch::video::CMaterialVertexAttributeMap> m_unk_34; // +0x34
    SInstanceMaterial *m_unk_38; // +0x38
};
}}
SIZE_IS(glitch::collada::SInstanceMaterial, 0x3C); // estimated
AT(glitch::collada::SInstanceMaterial, m_unk_0, 0x0);
AT(glitch::collada::SInstanceMaterial, m_unk_8, 0x8);
AT(glitch::collada::SInstanceMaterial, m_unk_38, 0x38);

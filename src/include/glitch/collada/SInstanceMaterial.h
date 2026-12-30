#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

namespace glitch { namespace collada {
// size about 0x3C (never allocated alone)
struct SInstanceMaterial {

    const char *m_unk_0; // +0x0
    int m_unk_4; // +0x4
    int m_unk_8; // +0x8
    char pad_C[40]; // +0xC
    glitch::ISharedMemoryBlockHeader<glitch::video::CMaterialVertexAttributeMap> *m_unk_34; // +0x34
    int m_unk_38; // +0x38
};
}}
SIZE_IS(glitch::collada::SInstanceMaterial, 0x3C); // estimated
AT(glitch::collada::SInstanceMaterial, m_unk_0, 0x0);
AT(glitch::collada::SInstanceMaterial, m_unk_8, 0x8);
AT(glitch::collada::SInstanceMaterial, m_unk_38, 0x38);

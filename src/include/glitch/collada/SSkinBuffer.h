#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

namespace glitch { namespace collada {
// size about 0x14 (never allocated alone)
struct SSkinBuffer {
    ~SSkinBuffer(); // 0x2efb04
    glitch::collada::SSkinBuffer &operator=(const glitch::collada::SSkinBuffer &); // 0x2efa42

    glitch::scene::CMeshBuffer *m_meshBuffer; // +0x0
    glitch::video::detail::IMaterialParameters<glitch::video::CMaterial, glitch::ISharedMemoryBlockHeader<glitch::video::CMaterial> > *m_unk_4; // +0x4
    glitch::ISharedMemoryBlockHeader<glitch::video::CMaterialVertexAttributeMap> *m_unk_8; // +0x8
    int m_unk_C; // +0xC
    bool m_unk_10; // +0x10
    bool m_unk_11; // +0x11
    bool m_unk_12; // +0x12
    char pad_13[1]; // +0x13
};
}}
SIZE_IS(glitch::collada::SSkinBuffer, 0x14); // estimated
AT(glitch::collada::SSkinBuffer, m_meshBuffer, 0x0);
AT(glitch::collada::SSkinBuffer, m_unk_C, 0xC);
AT(glitch::collada::SSkinBuffer, m_unk_12, 0x12);

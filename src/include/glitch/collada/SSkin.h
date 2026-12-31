#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/collada/SMatrix.h"

namespace glitch { namespace collada {
// size about 0x9C (never allocated alone)
struct SSkin {

    char pad_0[4]; // +0x0
    int m_unk_4; // +0x4
    char pad_8[8]; // +0x8
    glitch::collada::SMatrix m_matrix; // +0x10
    char pad_50[0x20]; // +0x50
    const char *m_unk_70; // +0x70, the mesh that is skinned, starts with #
    unsigned long m_unk_74; // +0x74
    int m_unk_78; // +0x78
    char pad_7C[4]; // +0x7C
    int m_unk_80; // +0x80
    char pad_84[8]; // +0x84
    int m_unk_8C; // +0x8C
    int m_unk_90; // +0x90
    boost::intrusive_ptr<glitch::video::IBuffer> m_buffer; // +0x94
    unsigned char m_unk_98; // +0x98
    char pad_99[3]; // +0x99
};
}}
SIZE_IS(glitch::collada::SSkin, 0x9C); // estimated
AT(glitch::collada::SSkin, m_unk_4, 0x4);
AT(glitch::collada::SSkin, m_unk_80, 0x80);
AT(glitch::collada::SSkin, m_unk_98, 0x98);

#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

// size about 0x58 (never allocated alone)
struct GLUmesh {

    int m_unk_0; // +0x0
    GLUhalfEdge *m_unk_4; // +0x4
    char pad_8[52]; // +0x8
    GLUface *m_glUface; // +0x3C
    int m_unk_40; // +0x40
    char pad_44[13]; // +0x44
    bool m_unk_51; // +0x51
    GLUhalfEdge *m_unk_54; // +0x54
};
SIZE_IS(GLUmesh, 0x58); // estimated
AT(GLUmesh, m_unk_0, 0x0);
AT(GLUmesh, m_unk_40, 0x40);
AT(GLUmesh, m_unk_54, 0x54);

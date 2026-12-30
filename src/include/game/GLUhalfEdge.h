#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

// size about 0x20 (never allocated alone)
struct GLUhalfEdge {

    int m_unk_0; // +0x0
    GLUhalfEdge *m_unk_4; // +0x4
    GLUhalfEdge *m_unk_8; // +0x8
    GLUhalfEdge *m_unk_C; // +0xC
    GLUvertex *m_glUvertex; // +0x10
    int m_unk_14; // +0x14
    int m_unk_18; // +0x18
    int m_unk_1C; // +0x1C
};
SIZE_IS(GLUhalfEdge, 0x20); // estimated
AT(GLUhalfEdge, m_unk_0, 0x0);
AT(GLUhalfEdge, m_glUvertex, 0x10);
AT(GLUhalfEdge, m_unk_1C, 0x1C);

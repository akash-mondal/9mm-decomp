#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

// size about 0x38 (never allocated alone)
struct GLUvertex {

    float m_unk_0; // +0x0
    float m_unk_4; // +0x4
    GLUhalfEdge *m_glUhalfEdge; // +0x8
    int m_unk_C; // +0xC
    double m_unk_10; // +0x10
    double m_unk_18; // +0x18
    double m_unk_20; // +0x20
    double m_unk_28; // +0x28
    double m_unk_30; // +0x30
};
SIZE_IS(GLUvertex, 0x38); // estimated
AT(GLUvertex, m_unk_0, 0x0);
AT(GLUvertex, m_unk_10, 0x10);
AT(GLUvertex, m_unk_30, 0x30);

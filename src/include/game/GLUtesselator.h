#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

// size about 0xBF0 (never allocated alone)
struct GLUtesselator {

    int m_unk_0; // +0x0
    int m_unk_4; // +0x4
    GLUmesh *m_glUmesh; // +0x8
    void (*m_unk_C)(); // +0xC
    double m_unk_10; // +0x10
    double m_unk_18; // +0x18
    double m_unk_20; // +0x20
    double m_unk_28[3]; // +0x28
    double m_unk_40[4]; // +0x40
    int m_unk_60; // +0x60
    bool m_unk_64; // +0x64
    DictList *m_dictList; // +0x68
    PriorityQSort *m_priorityQSort; // +0x6C
    GLUvertex *m_glUvertex; // +0x70
    void (*m_unk_74)(); // +0x74
    bool m_unk_78; // +0x78
    bool m_unk_79; // +0x79
    int m_unk_7C; // +0x7C
    void (*m_unk_80)(); // +0x80
    void (*m_unk_84)(); // +0x84
    void (*m_unk_88)(); // +0x88
    void (*m_unk_8C)(); // +0x8C
    void (*m_unk_90)(); // +0x90
    bool m_unk_94; // +0x94
    int m_unk_98; // +0x98
    char pad_9C[24]; // +0x9C
    int m_unk_B4; // +0xB4
    char pad_B8[2772]; // +0xB8
    void (*m_unk_B8C)(); // +0xB8C
    void (*m_unk_B90)(); // +0xB90
    void (*m_unk_B94)(); // +0xB94
    void (*m_unk_B98)(); // +0xB98
    void (*m_unk_B9C)(); // +0xB9C
    void (*m_unk_BA0)(); // +0xBA0
    char pad_BA4[72]; // +0xBA4
    void *m_unk_BEC; // +0xBEC
};
SIZE_IS(GLUtesselator, 0xBF0); // estimated
AT(GLUtesselator, m_unk_0, 0x0);
AT(GLUtesselator, m_unk_79, 0x79);
AT(GLUtesselator, m_unk_BEC, 0xBEC);

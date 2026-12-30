#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/res/SFixedVec.h"
#include "glitch/core/vector3d.h"

namespace glitch { namespace collada {
// size about 0xC8 (never allocated alone)
struct SGNPSEmitter {
    // how the particles turn to the camera
    struct SBillboard {
        bool m_enabled; // +0x0
        unsigned char m_mode; // +0x1
        bool m_unk_2; // +0x2
        bool m_lockSide; // +0x3
        bool m_lockUp; // +0x4
        glitch::core::vector3df m_side; // +0x8
        glitch::core::vector3df m_up; // +0x14
    };

    const char *m_unk_0; // +0x0
    char pad_4[4]; // +0x4
    int m_unk_8; // +0x8
    const float *m_unk_C; // +0xC, up to three numbers: the size of the emitter
    float m_unk_10; // +0x10
    float m_unk_14; // +0x14
    int m_unk_18; // +0x18
    int m_unk_1C; // +0x1C
    float m_unk_20; // +0x20
    float m_unk_24; // +0x24
    unsigned char m_unk_28; // +0x28
    const SBillboard *m_billboard; // +0x2C
    float m_unk_30; // +0x30
    float m_unk_34; // +0x34
    float m_unk_38; // +0x38
    unsigned char m_unk_3C; // +0x3C
    float m_unk_40; // +0x40
    float m_unk_44; // +0x44
    float m_unk_48; // +0x48
    unsigned char m_unk_4C; // +0x4C
    glitch::core::vector3df m_unk_50; // +0x50
    glitch::core::vector3df m_unk_5C; // +0x5C
    unsigned char m_unk_68; // +0x68
    unsigned char m_unk_69; // +0x69
    float m_unk_6C; // +0x6C
    float m_unk_70; // +0x70
    float m_unk_74; // +0x74
    float m_unk_78; // +0x78
    float m_unk_7C; // +0x7C
    unsigned char m_unk_80; // +0x80
    char pad_81[3]; // +0x81
    unsigned char m_unk_84; // +0x84
    glitch::core::vector3df m_unk_88; // +0x88
    glitch::core::vector3df m_unk_94; // +0x94
    char pad_A0[4]; // +0xA0
    glitch::core::vector3df m_unk_A4; // +0xA4
    char pad_B0[4]; // +0xB0
    float m_unk_B4; // +0xB4
    float m_unk_B8; // +0xB8
    float m_unk_BC; // +0xBC
    unsigned char m_unk_C0; // +0xC0
    char pad_C1[3]; // +0xC1
    unsigned char m_unk_C4; // +0xC4
    char pad_C5[1]; // +0xC5
    unsigned char m_unk_C6; // +0xC6
    char pad_C7[1]; // +0xC7
    char pad_C8[0x20]; // +0xC8
};
}}
SIZE_IS(glitch::collada::SGNPSEmitter, 0xE8);
AT(glitch::collada::SGNPSEmitter, m_unk_0, 0x0);
AT(glitch::collada::SGNPSEmitter, m_unk_5C, 0x5C);
AT(glitch::collada::SGNPSEmitter, m_unk_C6, 0xC6);

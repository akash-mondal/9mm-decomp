#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

namespace glitch { namespace collada {
// size about 0xC8 (never allocated alone)
struct SGNPSEmitter {

    const char *m_unk_0; // +0x0
    char pad_4[4]; // +0x4
    int m_unk_8; // +0x8
    int m_unk_C; // +0xC
    float m_unk_10; // +0x10
    float m_unk_14; // +0x14
    int m_unk_18; // +0x18
    int m_unk_1C; // +0x1C
    float m_unk_20; // +0x20
    float m_unk_24; // +0x24
    bool m_unk_28; // +0x28
    int m_unk_2C; // +0x2C
    float m_unk_30; // +0x30
    float m_unk_34; // +0x34
    float m_unk_38; // +0x38
    unsigned char m_unk_3C; // +0x3C
    float m_unk_40; // +0x40
    float m_unk_44; // +0x44
    float m_unk_48; // +0x48
    unsigned char m_unk_4C; // +0x4C
    int m_unk_50; // +0x50
    int m_unk_54; // +0x54
    int m_unk_58; // +0x58
    int m_unk_5C; // +0x5C
    int m_unk_60; // +0x60
    int m_unk_64; // +0x64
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
    int m_unk_88; // +0x88
    int m_unk_8C; // +0x8C
    int m_unk_90; // +0x90
    int m_unk_94; // +0x94
    int m_unk_98; // +0x98
    int m_unk_9C; // +0x9C
    char pad_A0[4]; // +0xA0
    int m_unk_A4; // +0xA4
    int m_unk_A8; // +0xA8
    int m_unk_AC; // +0xAC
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
};
}}
SIZE_IS(glitch::collada::SGNPSEmitter, 0xC8); // estimated
AT(glitch::collada::SGNPSEmitter, m_unk_0, 0x0);
AT(glitch::collada::SGNPSEmitter, m_unk_64, 0x64);
AT(glitch::collada::SGNPSEmitter, m_unk_C6, 0xC6);

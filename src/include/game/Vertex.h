#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "gameswf/rgba.h"

// size about 0x1E0 (never allocated alone)
struct Vertex {

    float m_unk_0; // +0x0
    float m_unk_4; // +0x4
    gameswf::rgba m_unk_8; // +0x8
    float m_unk_C; // +0xC
    float m_unk_10; // +0x10
    float m_unk_14; // +0x14
    float m_unk_18; // +0x18
    float m_unk_1C; // +0x1C
    float m_unk_20; // +0x20
    float m_unk_24; // +0x24
    int m_unk_28; // +0x28
    int m_unk_2C; // +0x2C
    float m_unk_30; // +0x30
    float m_unk_34; // +0x34
    float m_unk_38; // +0x38
    float m_unk_3C; // +0x3C
    int m_unk_40; // +0x40
    float m_unk_44; // +0x44
    float m_unk_48; // +0x48
    float m_unk_4C; // +0x4C
    float m_unk_50; // +0x50
    float m_unk_54; // +0x54
    float m_unk_58; // +0x58
    float m_unk_5C; // +0x5C
    float m_unk_60; // +0x60
    float m_unk_64; // +0x64
    float m_unk_68; // +0x68
    float m_unk_6C; // +0x6C
    float m_unk_70; // +0x70
    float m_unk_74; // +0x74
    float m_unk_78; // +0x78
    float m_unk_7C; // +0x7C
    float m_unk_80; // +0x80
    float m_unk_84; // +0x84
    float m_unk_88; // +0x88
    float m_unk_8C; // +0x8C
    float m_unk_90; // +0x90
    float m_unk_94; // +0x94
    float m_unk_98; // +0x98
    float m_unk_9C; // +0x9C
    float m_unk_A0; // +0xA0
    float m_unk_A4; // +0xA4
    float m_unk_A8; // +0xA8
    float m_unk_AC; // +0xAC
    float m_unk_B0; // +0xB0
    int m_unk_B4; // +0xB4
    float m_unk_B8; // +0xB8
    float m_unk_BC; // +0xBC
    float m_unk_C0; // +0xC0
    float m_unk_C4; // +0xC4
    int m_unk_C8; // +0xC8
    int m_unk_CC; // +0xCC
    float m_unk_D0; // +0xD0
    float m_unk_D4; // +0xD4
    float m_unk_D8; // +0xD8
    float m_unk_DC; // +0xDC
    int m_unk_E0; // +0xE0
    float m_unk_E4; // +0xE4
    float m_unk_E8; // +0xE8
    float m_unk_EC; // +0xEC
    float m_unk_F0; // +0xF0
    float m_unk_F4; // +0xF4
    float m_unk_F8; // +0xF8
    float m_unk_FC; // +0xFC
    float m_unk_100; // +0x100
    int m_unk_104; // +0x104
    float m_unk_108; // +0x108
    float m_unk_10C; // +0x10C
    float m_unk_110; // +0x110
    float m_unk_114; // +0x114
    int m_unk_118; // +0x118
    int m_unk_11C; // +0x11C
    float m_unk_120; // +0x120
    float m_unk_124; // +0x124
    float m_unk_128; // +0x128
    float m_unk_12C; // +0x12C
    int m_unk_130; // +0x130
    float m_unk_134; // +0x134
    float m_unk_138; // +0x138
    float m_unk_13C; // +0x13C
    float m_unk_140; // +0x140
    float m_unk_144; // +0x144
    float m_unk_148; // +0x148
    float m_unk_14C; // +0x14C
    float m_unk_150; // +0x150
    int m_unk_154; // +0x154
    float m_unk_158; // +0x158
    float m_unk_15C; // +0x15C
    float m_unk_160; // +0x160
    float m_unk_164; // +0x164
    int m_unk_168; // +0x168
    int m_unk_16C; // +0x16C
    float m_unk_170; // +0x170
    float m_unk_174; // +0x174
    float m_unk_178; // +0x178
    float m_unk_17C; // +0x17C
    int m_unk_180; // +0x180
    float m_unk_184; // +0x184
    float m_unk_188; // +0x188
    float m_unk_18C; // +0x18C
    int m_unk_190; // +0x190
    int m_unk_194; // +0x194
    float m_unk_198; // +0x198
    float m_unk_19C; // +0x19C
    float m_unk_1A0; // +0x1A0
    float m_unk_1A4; // +0x1A4
    int m_unk_1A8; // +0x1A8
    float m_unk_1AC; // +0x1AC
    float m_unk_1B0; // +0x1B0
    float m_unk_1B4; // +0x1B4
    float m_unk_1B8; // +0x1B8
    float m_unk_1BC; // +0x1BC
    float m_unk_1C0; // +0x1C0
    float m_unk_1C4; // +0x1C4
    float m_unk_1C8; // +0x1C8
    int m_unk_1CC; // +0x1CC
    float m_unk_1D0; // +0x1D0
    float m_unk_1D4; // +0x1D4
    float m_unk_1D8; // +0x1D8
    float m_unk_1DC; // +0x1DC
};
SIZE_IS(Vertex, 0x1E0); // estimated
AT(Vertex, m_unk_0, 0x0);
AT(Vertex, m_unk_F0, 0xF0);
AT(Vertex, m_unk_1DC, 0x1DC);

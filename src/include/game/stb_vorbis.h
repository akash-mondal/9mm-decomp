#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

// size about 0x5A8 (never allocated alone)
struct stb_vorbis {

    int m_unk_0; // +0x0
    int m_unk_4; // +0x4
    int m_unk_8; // +0x8
    int m_unk_C; // +0xC
    int m_unk_10; // +0x10
    vox::StreamCursorInterface *m_streamCursorInterface; // +0x14
    int m_unk_18; // +0x18
    char pad_1C[4]; // +0x1C
    unsigned int m_unk_20; // +0x20
    int m_unk_24; // +0x24
    int m_unk_28; // +0x28
    unsigned int m_unk_2C; // +0x2C
    char pad_30[4]; // +0x30
    int m_unk_34; // +0x34
    char pad_38[20]; // +0x38
    int m_unk_4C; // +0x4C
    int m_unk_50; // +0x50
    int m_unk_54; // +0x54
    int m_unk_58; // +0x58
    int m_unk_5C; // +0x5C
    int m_unk_60; // +0x60
    int m_unk_64; // +0x64
    int m_unk_68; // +0x68
    int m_unk_6C; // +0x6C
    int m_unk_70; // +0x70
    int m_unk_74; // +0x74
    char pad_78[8]; // +0x78
    int m_unk_80; // +0x80
    int m_unk_84; // +0x84
    char pad_88[4]; // +0x88
    int m_unk_8C; // +0x8C
    char pad_90[132]; // +0x90
    int m_unk_114; // +0x114
    char pad_118[132]; // +0x118
    int m_unk_19C; // +0x19C
    char pad_1A0[4]; // +0x1A0
    int m_unk_1A4; // +0x1A4
    int m_unk_1A8; // +0x1A8
    char pad_1AC[384]; // +0x1AC
    int m_unk_32C; // +0x32C
    float *m_unk_330[144]; // +0x330
    bool m_unk_570; // +0x570
    bool m_unk_571; // +0x571
    int m_unk_574; // +0x574
    int m_unk_578; // +0x578
    int m_unk_57C; // +0x57C
    unsigned int m_unk_580; // +0x580
    int m_unk_584; // +0x584
    int m_unk_588; // +0x588
    int m_unk_58C; // +0x58C
    int m_unk_590; // +0x590
    int m_unk_594; // +0x594
    char pad_598[8]; // +0x598
    int m_unk_5A0; // +0x5A0
    int m_unk_5A4; // +0x5A4
};
SIZE_IS(stb_vorbis, 0x5A8); // estimated
AT(stb_vorbis, m_unk_0, 0x0);
AT(stb_vorbis, m_unk_74, 0x74);
AT(stb_vorbis, m_unk_5A4, 0x5A4);

#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

// size about 0x830 (never allocated alone)
struct Codebook {

    int m_unk_0; // +0x0
    int m_unk_4; // +0x4
    int m_unk_8; // +0x8
    char pad_C[9]; // +0xC
    bool m_unk_15; // +0x15
    bool m_unk_16; // +0x16
    bool m_unk_17; // +0x17
    char pad_18[4]; // +0x18
    int m_unk_1C; // +0x1C
    int m_unk_20; // +0x20
    char pad_24[2048]; // +0x24
    int m_unk_824; // +0x824
    int m_unk_828; // +0x828
    int m_unk_82C; // +0x82C
};
SIZE_IS(Codebook, 0x830); // estimated
AT(Codebook, m_unk_0, 0x0);
AT(Codebook, m_unk_17, 0x17);
AT(Codebook, m_unk_82C, 0x82C);

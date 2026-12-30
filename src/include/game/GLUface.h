#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

// size about 0x18 (never allocated alone)
struct GLUface {

    int m_unk_0; // +0x0
    int m_unk_4; // +0x4
    int m_unk_8; // +0x8
    char pad_C[8]; // +0xC
    bool m_unk_14; // +0x14
    bool m_unk_15; // +0x15
    char pad_16[2]; // +0x16
};
SIZE_IS(GLUface, 0x18); // estimated
AT(GLUface, m_unk_0, 0x0);
AT(GLUface, m_unk_8, 0x8);
AT(GLUface, m_unk_15, 0x15);

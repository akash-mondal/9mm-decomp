#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

// size 0x1C
struct SLightData {

    int m_unk_0; // +0x0
    float m_unk_4; // +0x4
    float m_unk_8; // +0x8
    float m_unk_C; // +0xC
    float m_unk_10; // +0x10
    float m_unk_14; // +0x14
    int m_unk_18; // +0x18
};
SIZE_IS(SLightData, 0x1C);
AT(SLightData, m_unk_0, 0x0);
AT(SLightData, m_unk_C, 0xC);
AT(SLightData, m_unk_18, 0x18);

#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

// size 0x38
struct HitIndicator {

    char pad_0[40]; // +0x0
    int m_unk_28; // +0x28
    int m_unk_2C; // +0x2C
    int m_unk_30; // +0x30
    int m_unk_34; // +0x34
};
SIZE_IS(HitIndicator, 0x38);
AT(HitIndicator, m_unk_28, 0x28);
AT(HitIndicator, m_unk_34, 0x34);

#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

// size 0x10
struct PlayerPosition {

    float m_unk_0; // +0x0
    float m_unk_4; // +0x4
    float m_unk_8; // +0x8
    int m_unk_C; // +0xC
};
SIZE_IS(PlayerPosition, 0x10);
AT(PlayerPosition, m_unk_0, 0x0);
AT(PlayerPosition, m_unk_C, 0xC);

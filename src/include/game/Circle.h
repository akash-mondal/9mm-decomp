#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

// size about 0x2C (never allocated alone)
struct Circle {
    void Draw(const glitch::core::vector3df &, float); // 0x94ff8

    float m_unk_0; // +0x0
    float m_unk_4; // +0x4
    float m_unk_8; // +0x8
    float m_unk_C; // +0xC
    float m_unk_10; // +0x10
    float m_unk_14; // +0x14
    char pad_18[12]; // +0x18
    float m_unk_24; // +0x24
    float m_unk_28; // +0x28
};
SIZE_IS(Circle, 0x2C); // estimated
AT(Circle, m_unk_0, 0x0);
AT(Circle, m_unk_10, 0x10);
AT(Circle, m_unk_28, 0x28);

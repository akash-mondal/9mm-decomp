#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/core/vector3d.h"

// size 0x30
struct Circle {
    void Draw(const glitch::core::vector3df &, float); // 0x94ff8

    glitch::core::vector3df m_unk_0; // +0x0
    glitch::core::vector3df m_unk_C; // +0xC
    glitch::core::vector3df m_unk_18; // +0x18
    float m_unk_24; // +0x24
    float m_unk_28; // +0x28
    float m_unk_2C; // +0x2C
};
SIZE_IS(Circle, 0x30);
AT(Circle, m_unk_0, 0x0);
AT(Circle, m_unk_C, 0xC);
AT(Circle, m_unk_28, 0x28);

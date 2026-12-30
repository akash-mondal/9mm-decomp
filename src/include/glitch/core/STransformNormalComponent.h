#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

namespace glitch { namespace core {
// size about 0x44 (never allocated alone)
struct STransformNormalComponent {

    float m_unk_0; // +0x0
    float m_unk_4; // +0x4
    float m_unk_8; // +0x8
    char pad_C[4]; // +0xC
    float m_unk_10; // +0x10
    float m_unk_14; // +0x14
    float m_unk_18; // +0x18
    char pad_1C[4]; // +0x1C
    float m_unk_20; // +0x20
    float m_unk_24; // +0x24
    float m_unk_28; // +0x28
    char pad_2C[20]; // +0x2C
    bool m_unk_40; // +0x40
    char pad_41[3]; // +0x41
};
}}
SIZE_IS(glitch::core::STransformNormalComponent, 0x44); // estimated
AT(glitch::core::STransformNormalComponent, m_unk_0, 0x0);
AT(glitch::core::STransformNormalComponent, m_unk_18, 0x18);
AT(glitch::core::STransformNormalComponent, m_unk_40, 0x40);

#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

namespace glitch { namespace core {
// size about 0x4C (never allocated alone)
struct STransformPositionComponent {
    HEADER_INLINE void setConvertType(void *); // 0x3add10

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
    char pad_2C[4]; // +0x2C
    float m_unk_30; // +0x30
    float m_unk_34; // +0x34
    float m_unk_38; // +0x38
    char pad_3C[4]; // +0x3C
    bool m_unk_40; // +0x40
    const glitch::core::vector3df *m_unk_44; // +0x44
    int m_unk_48; // +0x48
};
}}
SIZE_IS(glitch::core::STransformPositionComponent, 0x4C); // estimated
AT(glitch::core::STransformPositionComponent, m_unk_0, 0x0);
AT(glitch::core::STransformPositionComponent, m_unk_24, 0x24);
AT(glitch::core::STransformPositionComponent, m_unk_48, 0x48);

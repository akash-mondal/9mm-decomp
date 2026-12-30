#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

namespace glitch { namespace core {
// size about 0x4C (never allocated alone)
struct STransformTexCoordComponent {
    HEADER_INLINE void setConvertType(void *); // 0x3adc82

    float m_unk_0; // +0x0
    float m_unk_4; // +0x4
    char pad_8[8]; // +0x8
    float m_unk_10; // +0x10
    float m_unk_14; // +0x14
    char pad_18[8]; // +0x18
    float m_unk_20; // +0x20
    float m_unk_24; // +0x24
    char pad_28[24]; // +0x28
    bool m_unk_40; // +0x40
    int m_unk_44; // +0x44
    int m_unk_48; // +0x48
};
}}
SIZE_IS(glitch::core::STransformTexCoordComponent, 0x4C); // estimated
AT(glitch::core::STransformTexCoordComponent, m_unk_0, 0x0);
AT(glitch::core::STransformTexCoordComponent, m_unk_20, 0x20);
AT(glitch::core::STransformTexCoordComponent, m_unk_48, 0x48);

#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

namespace glitch { namespace collada {
// size about 0x20 (never allocated alone)
struct SAnimation {
    struct SSampler {
        int m_interpolation; // +0x0, 0 none
        int m_timeType; // +0x4, 1 bytes, 3 shorts (both 30 per second), 4 milliseconds
        char pad_8[4]; // +0x8
        int m_timeIndex; // +0xC
        int m_type; // +0x10, 1 bytes, 6 floats
        int m_componentCount; // +0x14
        int m_outputIndex; // +0x18
    };
    struct STarget {
        int m_componentMask; // +0x0
        int m_componentCount; // +0x4
        const void *m_defaultValue; // +0x8
    };
    struct SOffsetScale {
        unsigned int m_type; // +0x0
        const float *m_scales; // +0x4
        const float *m_offsets; // +0x8
    };

    const char *m_unk_0; // +0x0
    char pad_4[4]; // +0x4
    const SSampler *m_unk_8; // +0x8
    int m_channelCount; // +0xC
    const glitch::collada::SChannel *m_unk_10; // +0x10
    union { int m_unk_14; const glitch::collada::CAnimationTrackEx *m_trackEx; }; // +0x14
    const STarget *m_unk_18; // +0x18
    const SOffsetScale *m_unk_1C; // +0x1C
};
}}
SIZE_IS(glitch::collada::SAnimation, 0x20); // estimated
AT(glitch::collada::SAnimation, m_unk_8, 0x8);
AT(glitch::collada::SAnimation, m_unk_1C, 0x1C);

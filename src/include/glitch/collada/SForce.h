#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

namespace glitch { namespace collada {
// size about 0x10 (never allocated alone)
struct SForce {
    struct SWind {
        float m_strength; // +0x0
        float m_decay; // +0x4
        int m_type; // +0x8
        float m_turbulence; // +0xC
        float m_frequency; // +0x10
        float m_scale; // +0x14
    };
    struct SGravity {
        float m_strength; // +0x0
        float m_decay; // +0x4
        int m_type; // +0x8
    };
    struct SDeflector {
        float m_bounce; // +0x0
        float m_variation; // +0x4
        float m_chaos; // +0x8
        float m_friction; // +0xC
        float m_inheritVelocity; // +0x10
        float m_width; // +0x14
        float m_length; // +0x18
    };
    const char *m_unk_0; // +0x0
    char pad_4[4]; // +0x4
    int m_unk_8; // +0x8
    union {
        const SWind *m_wind; // +0xC
        const SGravity *m_gravity;
        const SDeflector *m_deflector;
    };
};
}}
SIZE_IS(glitch::collada::SForce, 0x10); // estimated
AT(glitch::collada::SForce, m_unk_8, 0x8);

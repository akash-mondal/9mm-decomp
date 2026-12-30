#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

namespace glitch { namespace ps {
// size about 0x4 (never allocated alone)
struct PWind {
    struct parameters_type;
    // size about 0x20 (never allocated alone)
    struct parameters_type {

        int m_unk_0; // +0x0
        float m_unk_4; // +0x4
        float m_unk_8; // +0x8
        float m_unk_C; // +0xC
        float m_unk_10; // +0x10
        float m_unk_14; // +0x14
        float m_unk_18; // +0x18
        float m_unk_1C; // +0x1C
    };
    template<typename M0> void apply(typename glitch::ps::IParticleContext<M0>::ParticleItt, typename glitch::ps::IParticleContext<M0>::ParticleItt, glitch::ps::IParticleContext<M0> *); // 0x2d6b74

    int m_unk_0; // +0x0
};
}}
SIZE_IS(glitch::ps::PWind, 0x4); // estimated
AT(glitch::ps::PWind, m_unk_0, 0x0);
SIZE_IS(glitch::ps::PWind::parameters_type, 0x20); // estimated
AT(glitch::ps::PWind::parameters_type, m_unk_0, 0x0);
AT(glitch::ps::PWind::parameters_type, m_unk_10, 0x10);
AT(glitch::ps::PWind::parameters_type, m_unk_1C, 0x1C);

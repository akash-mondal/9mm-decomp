#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

namespace glitch { namespace ps {
// size about 0x4 (never allocated alone)
struct PGravity {
    struct parameters_type;
    // size not seen
    struct parameters_type {
    };
    template<typename M0> void apply(typename glitch::ps::IParticleContext<M0>::ParticleItt, typename glitch::ps::IParticleContext<M0>::ParticleItt, glitch::ps::IParticleContext<M0> *); // 0x2d66dc

    int m_unk_0; // +0x0
};
}}
SIZE_IS(glitch::ps::PGravity, 0x4); // estimated
AT(glitch::ps::PGravity, m_unk_0, 0x0);

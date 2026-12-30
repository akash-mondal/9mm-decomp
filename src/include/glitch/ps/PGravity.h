#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

namespace glitch { namespace ps {
// size about 0x4 (never allocated alone)
struct PGravity {
    enum { Priority = 0 };
    struct Parameters {
        glitch::core::matrix4 *m_matrix; // +0x0
        float m_strength; // +0x4
        float m_decay; // +0x8
        int m_type; // +0xC, 0: pulls along an axis, otherwise to the centre
    };
    typedef Parameters parameters_type;

    explicit PGravity(Parameters &parameters) : m_parameters(&parameters) {}
    template<typename M0> void apply(typename glitch::ps::IParticleContext<M0>::ParticleItt, typename glitch::ps::IParticleContext<M0>::ParticleItt, glitch::ps::IParticleContext<M0> *); // 0x2d66dc

    Parameters *m_parameters; // +0x0
};
}}

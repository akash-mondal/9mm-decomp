#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

namespace glitch { namespace ps {
// size about 0x4 (never allocated alone)
struct PWind {
    enum { Priority = 0 };
    struct Parameters {
        glitch::core::matrix4 *m_matrix; // +0x0
        float m_strength; // +0x4
        float m_decay; // +0x8
        float m_turbulence; // +0xC
        float m_frequency; // +0x10
        float m_scale; // +0x14
        int m_type; // +0x18, 0: blows along an axis, otherwise from the centre
    };
    typedef Parameters parameters_type;

    explicit PWind(Parameters &parameters) : m_parameters(&parameters) {}
    template<typename M0> void apply(typename glitch::ps::IParticleContext<M0>::ParticleItt, typename glitch::ps::IParticleContext<M0>::ParticleItt, glitch::ps::IParticleContext<M0> *); // 0x2d6b74

    Parameters *m_parameters; // +0x0
};
}}

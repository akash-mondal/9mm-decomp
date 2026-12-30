#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/core/CMatrix4.h"
#include "glitch/ps/PWind.h"

namespace glitch { namespace ps {
// size about 0x48 (never allocated alone)
struct PDeflector {
    enum { Priority = 1 };
    struct Parameters {
        glitch::core::matrix4 *m_matrix; // +0x0
        float m_bounce; // +0x4
        float m_variation; // +0x8
        float m_chaos; // +0xC
        float m_friction; // +0x10
        float m_inheritVelocity; // +0x14
        float m_width; // +0x18
        float m_length; // +0x1C
    };
    typedef Parameters parameters_type;

    HEADER_INLINE PDeflector(glitch::ps::PDeflector::Parameters &); // 0x2d470e
    HEADER_INLINE float GetFrictionCoefficient(float, float, float, float); // 0x2d45c6
    template<typename M0> void apply(typename glitch::ps::IParticleContext<M0>::ParticleItt, typename glitch::ps::IParticleContext<M0>::ParticleItt, glitch::ps::IParticleContext<M0> *); // 0x2d7190

    Parameters *m_parameters; // +0x0
    glitch::core::matrix4 m_previousMatrix; // +0x4
};
}}

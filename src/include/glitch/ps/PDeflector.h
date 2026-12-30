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
    struct Parameters;
    struct parameters_type;
    // size not seen
    struct parameters_type {
    };
    HEADER_INLINE PDeflector(glitch::ps::PDeflector::Parameters &); // 0x2d470e
    HEADER_INLINE float GetFrictionCoefficient(float, float, float, float); // 0x2d45c6
    template<typename M0> void apply(typename glitch::ps::IParticleContext<M0>::ParticleItt, typename glitch::ps::IParticleContext<M0>::ParticleItt, glitch::ps::IParticleContext<M0> *); // 0x2d7190

    glitch::ps::PWind::parameters_type *m_parameters_type; // +0x0
    glitch::core::matrix4 m_unk_4; // +0x4
};
}}
SIZE_IS(glitch::ps::PDeflector, 0x48); // estimated
AT(glitch::ps::PDeflector, m_parameters_type, 0x0);
AT(glitch::ps::PDeflector, m_unk_4, 0x4);

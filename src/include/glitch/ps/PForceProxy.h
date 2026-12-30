#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/ps/PForce.h"

namespace glitch { namespace ps {
// size 0x10, from glitch::ps::PForceProxy<glitch::ps::SParticle, glitch::ps::PWind>
template<typename T0, typename T1> struct PForceProxy : glitch::ps::PForce<T0>, T1 {
    explicit PForceProxy(typename T1::parameters_type &parameters) : glitch::ps::PForce<T0>(&parameters, T1::Priority), T1(parameters) {}
    virtual void apply(typename glitch::ps::IParticleContext<T0>::ParticleItt it, typename glitch::ps::IParticleContext<T0>::ParticleItt end, glitch::ps::IParticleContext<T0> *context) // slot +0x08 0x2d6e5a
    {
        T1::apply(it, end, context);
    }
};
}}

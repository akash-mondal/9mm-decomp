#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/ps/PWind.h"

namespace glitch { namespace ps {
// size about 0xC (never allocated alone), from glitch::ps::PForce<glitch::ps::SParticle>
template<typename T0> struct PForce {
    PForce(void *parameters, int priority) : m_parameters(parameters), m_priority(priority) {}
    virtual ~PForce() {} // slot +0x00
    virtual void apply(typename glitch::ps::IParticleContext<T0>::ParticleItt, typename glitch::ps::IParticleContext<T0>::ParticleItt, glitch::ps::IParticleContext<T0> *) = 0; // slot +0x08

    void *m_parameters; // +0x4
    int m_priority; // +0x8
};
}}

#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/ps/PDeflector.h"
#include "glitch/ps/PWind.h"

namespace glitch { namespace ps {
// size about 0x54 (never allocated alone), from glitch::ps::PForce<glitch::ps::SParticle>
template<typename T0> struct PForce {
    virtual ~PForce(); // slot +0x00
    virtual void apply(__gnu_cxx::__normal_iterator<T0 *, std::vector<T0, glitch::core::SAllocator<T0> > >, __gnu_cxx::__normal_iterator<T0 *, std::vector<T0, glitch::core::SAllocator<T0> > >, glitch::ps::IParticleContext<T0> *) = 0; // slot +0x08

    glitch::ps::PWind::parameters_type *m_parameters_type; // +0x4
    int m_unk_8; // +0x8
    glitch::ps::PDeflector m_pDeflector; // +0xC
};
}}

#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/ps/PForce.h"

namespace glitch { namespace ps {
// size 0x10, from glitch::ps::PForceProxy<glitch::ps::SParticle, glitch::ps::PWind>
template<typename T0, typename T1> struct PForceProxy : glitch::ps::PForce<T0> {
    virtual ~PForceProxy(); // slot +0x00
    HEADER_INLINE virtual void apply(__gnu_cxx::__normal_iterator<T0 *, std::vector<T0, glitch::core::SAllocator<T0> > >, __gnu_cxx::__normal_iterator<T0 *, std::vector<T0, glitch::core::SAllocator<T0> > >, glitch::ps::IParticleContext<T0> *); // slot +0x08 0x2d6e5a
};
}}

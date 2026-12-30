#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/ps/IParticleContext.h"

namespace glitch { namespace ps {
// size about 0x84 (never allocated alone), from glitch::ps::PSpinModel<glitch::ps::SParticle>
template<typename T0> struct PSpinModel : glitch::ps::IParticleContext<T0> {
    struct PSpinType;
    virtual ~PSpinModel(); // slot +0x00
    virtual void initPSpinModel(); // slot +0x08 0x2dfa74
    virtual void initPSpin(__gnu_cxx::__normal_iterator<T0 *, std::vector<T0, glitch::core::SAllocator<T0> > >, __gnu_cxx::__normal_iterator<T0 *, std::vector<T0, glitch::core::SAllocator<T0> > >); // slot +0x0C 0x2e0d8c
    virtual void applyPSpin(__gnu_cxx::__normal_iterator<T0 *, std::vector<T0, glitch::core::SAllocator<T0> > >, __gnu_cxx::__normal_iterator<T0 *, std::vector<T0, glitch::core::SAllocator<T0> > >); // slot +0x10 0x2e0638

    PSpinModel(); // 0x2e569e
};
}}

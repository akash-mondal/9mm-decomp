#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/ps/IParticleContext.h"

namespace glitch { namespace ps {
// size about 0xEC (never allocated alone), from glitch::ps::GNPSSpinModel<glitch::ps::GNPSParticle>
template<typename T0> struct GNPSSpinModel : glitch::ps::IParticleContext<T0> {
    struct PSpinType;
    virtual ~GNPSSpinModel(); // slot +0x00
    virtual void initPSpinModel(); // slot +0x08 0x3c99d4
    virtual void initPSpin(__gnu_cxx::__normal_iterator<T0 *, std::vector<T0, glitch::core::SAllocator<T0> > >, __gnu_cxx::__normal_iterator<T0 *, std::vector<T0, glitch::core::SAllocator<T0> > >); // slot +0x0C 0x3cf6d8
    virtual void applyPSpin(__gnu_cxx::__normal_iterator<T0 *, std::vector<T0, glitch::core::SAllocator<T0> > >, __gnu_cxx::__normal_iterator<T0 *, std::vector<T0, glitch::core::SAllocator<T0> > >); // slot +0x10 0x3d00ca

    GNPSSpinModel(); // 0x3d0bd2
};
}}

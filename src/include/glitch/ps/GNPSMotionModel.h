#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/ps/IParticleContext.h"

namespace glitch { namespace ps {
// size about 0x98 (never allocated alone), from glitch::ps::GNPSMotionModel<glitch::ps::GNPSParticle>
template<typename T0> struct GNPSMotionModel : glitch::ps::IParticleContext<T0> {
    virtual ~GNPSMotionModel(); // slot +0x00
    virtual void initPMotionModel(); // slot +0x08 0x3c99a4
    virtual void initPMotion(__gnu_cxx::__normal_iterator<T0 *, std::vector<T0, glitch::core::SAllocator<T0> > >, __gnu_cxx::__normal_iterator<T0 *, std::vector<T0, glitch::core::SAllocator<T0> > >); // slot +0x0C 0x3cfc86
    virtual void applyPMotion(__gnu_cxx::__normal_iterator<T0 *, std::vector<T0, glitch::core::SAllocator<T0> > >, __gnu_cxx::__normal_iterator<T0 *, std::vector<T0, glitch::core::SAllocator<T0> > >); // slot +0x10 0x3cb8ea

    GNPSMotionModel(); // 0x3d0de8
};
}}

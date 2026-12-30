#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/ps/IParticleContext.h"

namespace glitch { namespace ps {
// size about 0xAC (never allocated alone), from glitch::ps::GNPSColorModel<glitch::ps::GNPSParticle>
template<typename T0> struct GNPSColorModel : glitch::ps::IParticleContext<T0> {
    struct PAnimKeyMapping;
    virtual ~GNPSColorModel(); // slot +0x00
    virtual void initPColorModel(); // slot +0x08 0x3c9966
    virtual void initPColor(__gnu_cxx::__normal_iterator<T0 *, std::vector<T0, glitch::core::SAllocator<T0> > >, __gnu_cxx::__normal_iterator<T0 *, std::vector<T0, glitch::core::SAllocator<T0> > >); // slot +0x0C 0x3cc700
    virtual bool hasColorAnimationTrack(); // slot +0x10 0x3c997e
    virtual void applyPColor(__gnu_cxx::__normal_iterator<T0 *, std::vector<T0, glitch::core::SAllocator<T0> > >, __gnu_cxx::__normal_iterator<T0 *, std::vector<T0, glitch::core::SAllocator<T0> > >); // slot +0x14 0x3cb640

    GNPSColorModel(); // 0x3d105a
};
}}

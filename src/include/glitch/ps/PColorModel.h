#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/ps/IParticleContext.h"

namespace glitch { namespace ps {
// size about 0x84 (never allocated alone), from glitch::ps::PColorModel<glitch::ps::SParticle>
template<typename T0> struct PColorModel : glitch::ps::IParticleContext<T0> {
    struct PAnimKeyMapping;
    virtual ~PColorModel(); // slot +0x00
    virtual void initPColorModel(); // slot +0x08 0x2dfa06
    virtual void initPColor(__gnu_cxx::__normal_iterator<T0 *, std::vector<T0, glitch::core::SAllocator<T0> > >, __gnu_cxx::__normal_iterator<T0 *, std::vector<T0, glitch::core::SAllocator<T0> > >); // slot +0x0C 0x2e10ae
    virtual bool hasColorAnimationTrack(); // slot +0x10 0x2dfa1e
    virtual void applyPColor(__gnu_cxx::__normal_iterator<T0 *, std::vector<T0, glitch::core::SAllocator<T0> > >, __gnu_cxx::__normal_iterator<T0 *, std::vector<T0, glitch::core::SAllocator<T0> > >); // slot +0x14 0x2e0a38

    PColorModel(); // 0x2e59e6
};
}}

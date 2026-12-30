#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/ps/IParticleContext.h"

namespace glitch { namespace ps {
// size about 0x70 (never allocated alone), from glitch::ps::PForcesModel<glitch::ps::SParticle>
template<typename T0> struct PForcesModel : virtual glitch::ps::IParticleContext<T0> {
    virtual ~PForcesModel(); // slot +0x00
    HEADER_INLINE virtual int addPForce(glitch::ps::PForce<T0> *); // slot +0x08 0x2e035a
    virtual void removePForce(glitch::ps::PForce<T0> *); // slot +0x0C 0x2e09ca
    HEADER_INLINE virtual void removePForce(int); // slot +0x10 0x2e0ca8
    HEADER_INLINE virtual void initPForcesModel(); // slot +0x14 0x2e0208
    HEADER_INLINE virtual void initPForces(__gnu_cxx::__normal_iterator<T0 *, std::vector<T0, glitch::core::SAllocator<T0> > >, __gnu_cxx::__normal_iterator<T0 *, std::vector<T0, glitch::core::SAllocator<T0> > >); // slot +0x18 0x2dfa5c
    virtual void applyPForces(__gnu_cxx::__normal_iterator<T0 *, std::vector<T0, glitch::core::SAllocator<T0> > >, __gnu_cxx::__normal_iterator<T0 *, std::vector<T0, glitch::core::SAllocator<T0> > >); // slot +0x1C 0x2e0964

    HEADER_INLINE void sortForces(); // 0x2e01c6

    std::vector<glitch::ps::PForce<T0> *, glitch::core::SAllocator<glitch::ps::PForce<T0> *> > m_unk_4; // +0x4
    bool m_unk_10; // +0x10
};
}}

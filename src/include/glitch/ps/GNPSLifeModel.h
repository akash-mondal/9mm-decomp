#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/ps/IParticleContext.h"

namespace glitch { namespace ps {
// size about 0x68 (never allocated alone), from glitch::ps::GNPSLifeModel<glitch::ps::GNPSParticle>
template<typename T0> struct GNPSLifeModel : virtual glitch::ps::IParticleContext<T0> {
    virtual ~GNPSLifeModel(); // slot +0x00
    HEADER_INLINE virtual void initPLifeModel(); // slot +0x08 0x3c99ee
    virtual void initPLife(__gnu_cxx::__normal_iterator<T0 *, std::vector<T0, glitch::core::SAllocator<T0> > >, __gnu_cxx::__normal_iterator<T0 *, std::vector<T0, glitch::core::SAllocator<T0> > >); // slot +0x0C 0x3cc604
    HEADER_INLINE virtual void applyPLife(__gnu_cxx::__normal_iterator<T0 *, std::vector<T0, glitch::core::SAllocator<T0> > >, __gnu_cxx::__normal_iterator<T0 *, std::vector<T0, glitch::core::SAllocator<T0> > >); // slot +0x10 0x3c9ff8

    HEADER_INLINE GNPSLifeModel(); // 0x3d0b6e

    float m_unk_4; // +0x4
    float m_unk_8; // +0x8
};
}}

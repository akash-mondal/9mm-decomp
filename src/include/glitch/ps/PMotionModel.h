#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/core/vector3d.h"
#include "glitch/ps/IParticleContext.h"

namespace glitch { namespace ps {
// size about 0x78 (never allocated alone), from glitch::ps::PMotionModel<glitch::ps::SParticle>
template<typename T0> struct PMotionModel : virtual glitch::ps::IParticleContext<T0> {
    virtual ~PMotionModel(); // slot +0x00
    HEADER_INLINE virtual void initPMotionModel(); // slot +0x08 0x2dfa44
    virtual void initPMotion(__gnu_cxx::__normal_iterator<T0 *, std::vector<T0, glitch::core::SAllocator<T0> > >, __gnu_cxx::__normal_iterator<T0 *, std::vector<T0, glitch::core::SAllocator<T0> > >); // slot +0x0C 0x2e3618
    HEADER_INLINE virtual void applyPMotion(__gnu_cxx::__normal_iterator<T0 *, std::vector<T0, glitch::core::SAllocator<T0> > >, __gnu_cxx::__normal_iterator<T0 *, std::vector<T0, glitch::core::SAllocator<T0> > >); // slot +0x10 0x2e0c3c

    HEADER_INLINE PMotionModel(); // 0x2e57a0

    glitch::core::vector3df m_unk_4; // +0x4
    float m_unk_10; // +0x10
    float m_unk_14; // +0x14
    float m_unk_18; // +0x18
};
}}

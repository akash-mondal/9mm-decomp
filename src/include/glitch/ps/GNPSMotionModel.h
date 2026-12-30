#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/core/vector3d.h"
#include "glitch/ps/IParticleContext.h"

namespace glitch { namespace ps {
// size about 0x98 (never allocated alone), from glitch::ps::GNPSMotionModel<glitch::ps::GNPSParticle>
template<typename T0> struct GNPSMotionModel : virtual glitch::ps::IParticleContext<T0> {
    virtual ~GNPSMotionModel(); // slot +0x00
    HEADER_INLINE virtual void initPMotionModel(); // slot +0x08 0x3c99a4
    virtual void initPMotion(__gnu_cxx::__normal_iterator<T0 *, std::vector<T0, glitch::core::SAllocator<T0> > >, __gnu_cxx::__normal_iterator<T0 *, std::vector<T0, glitch::core::SAllocator<T0> > >); // slot +0x0C 0x3cfc86
    HEADER_INLINE virtual void applyPMotion(__gnu_cxx::__normal_iterator<T0 *, std::vector<T0, glitch::core::SAllocator<T0> > >, __gnu_cxx::__normal_iterator<T0 *, std::vector<T0, glitch::core::SAllocator<T0> > >); // slot +0x10 0x3cb8ea

    HEADER_INLINE GNPSMotionModel(); // 0x3d0de8

    glitch::core::vector3df m_unk_4; // +0x4
    glitch::core::vector3df m_unk_10; // +0x10
    float m_unk_1C; // +0x1C
    float m_unk_20; // +0x20
    int m_unk_24; // +0x24
    int m_unk_28; // +0x28
    float m_unk_2C; // +0x2C
    float m_unk_30; // +0x30
    float m_unk_34; // +0x34
    float m_unk_38; // +0x38
};
}}

#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/core/CMatrix4.h"
#include "glitch/core/vector3d.h"
#include "glitch/ps/IParticleContext.h"

namespace glitch { namespace ps {
// size about 0xEC (never allocated alone), from glitch::ps::GNPSSpinModel<glitch::ps::GNPSParticle>
template<typename T0> struct GNPSSpinModel : virtual glitch::ps::IParticleContext<T0> {
    enum PSpinType { PSPIN_TYPE_0 = 0 }; // values seen in the code, names unknown
    virtual ~GNPSSpinModel(); // slot +0x00
    HEADER_INLINE virtual void initPSpinModel(); // slot +0x08 0x3c99d4
    virtual void initPSpin(__gnu_cxx::__normal_iterator<T0 *, std::vector<T0, glitch::core::SAllocator<T0> > >, __gnu_cxx::__normal_iterator<T0 *, std::vector<T0, glitch::core::SAllocator<T0> > >); // slot +0x0C 0x3cf6d8
    HEADER_INLINE virtual void applyPSpin(__gnu_cxx::__normal_iterator<T0 *, std::vector<T0, glitch::core::SAllocator<T0> > >, __gnu_cxx::__normal_iterator<T0 *, std::vector<T0, glitch::core::SAllocator<T0> > >); // slot +0x10 0x3d00ca

    HEADER_INLINE GNPSSpinModel(); // 0x3d0bd2

    float m_unk_4; // +0x4
    float m_unk_8; // +0x8
    float m_unk_C; // +0xC
    float m_unk_10; // +0x10
    glitch::core::vector3df m_unk_14; // +0x14
    glitch::core::vector3df m_unk_20; // +0x20
    int m_unk_2C; // +0x2C
    int m_unk_30; // +0x30
    glitch::core::matrix4 m_unk_34; // +0x34
    glitch::core::vector3df m_unk_78; // +0x78
    int m_unk_84; // +0x84
    float m_unk_88; // +0x88
    int m_unk_8C; // +0x8C
};
}}

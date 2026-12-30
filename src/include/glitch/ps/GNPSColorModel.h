#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/ps/IParticleContext.h"
#include "glitch/video/SColor.h"

namespace glitch { namespace ps {
// size about 0xAC (never allocated alone), from glitch::ps::GNPSColorModel<glitch::ps::GNPSParticle>
template<typename T0> struct GNPSColorModel : virtual glitch::ps::IParticleContext<T0> {
    enum PAnimKeyMapping { PANIM_KEY_MAPPING_0 = 0 }; // values seen in the code, names unknown
    virtual ~GNPSColorModel(); // slot +0x00
    HEADER_INLINE virtual void initPColorModel(); // slot +0x08 0x3c9966
    virtual void initPColor(__gnu_cxx::__normal_iterator<T0 *, std::vector<T0, glitch::core::SAllocator<T0> > >, __gnu_cxx::__normal_iterator<T0 *, std::vector<T0, glitch::core::SAllocator<T0> > >); // slot +0x0C 0x3cc700
    HEADER_INLINE virtual bool hasColorAnimationTrack(); // slot +0x10 0x3c997e
    HEADER_INLINE virtual void applyPColor(__gnu_cxx::__normal_iterator<T0 *, std::vector<T0, glitch::core::SAllocator<T0> > >, __gnu_cxx::__normal_iterator<T0 *, std::vector<T0, glitch::core::SAllocator<T0> > >); // slot +0x14 0x3cb640

    HEADER_INLINE GNPSColorModel(); // 0x3d105a

    int m_unk_4; // +0x4
    int m_unk_8; // +0x8
    int m_unk_C; // +0xC
    float m_unk_10; // +0x10
    float m_unk_14; // +0x14
    float m_unk_18; // +0x18
    float m_unk_1C; // +0x1C
    float m_unk_20; // +0x20
    float m_unk_24; // +0x24
    float m_unk_28; // +0x28
    glitch::video::SColor m_color; // +0x2C
    float m_unk_30; // +0x30
    int m_unk_34; // +0x34
    int m_unk_38; // +0x38
    int m_unk_3C; // +0x3C
    int m_unk_40; // +0x40
    int m_unk_44; // +0x44
    int m_unk_48; // +0x48
    int m_unk_4C; // +0x4C
};
}}

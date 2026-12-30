#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/ps/IParticleContext.h"

namespace glitch { namespace ps {
// size about 0x84 (never allocated alone), from glitch::ps::PColorModel<glitch::ps::SParticle>
template<typename T0> struct PColorModel : virtual glitch::ps::IParticleContext<T0> {
    enum PAnimKeyMapping { PANIM_KEY_MAPPING_0 = 0 }; // values seen in the code, names unknown
    virtual ~PColorModel(); // slot +0x00
    HEADER_INLINE virtual void initPColorModel(); // slot +0x08 0x2dfa06
    virtual void initPColor(__gnu_cxx::__normal_iterator<T0 *, std::vector<T0, glitch::core::SAllocator<T0> > >, __gnu_cxx::__normal_iterator<T0 *, std::vector<T0, glitch::core::SAllocator<T0> > >); // slot +0x0C 0x2e10ae
    HEADER_INLINE virtual bool hasColorAnimationTrack(); // slot +0x10 0x2dfa1e
    HEADER_INLINE virtual void applyPColor(__gnu_cxx::__normal_iterator<T0 *, std::vector<T0, glitch::core::SAllocator<T0> > >, __gnu_cxx::__normal_iterator<T0 *, std::vector<T0, glitch::core::SAllocator<T0> > >); // slot +0x14 0x2e0a38

    HEADER_INLINE PColorModel(); // 0x2e59e6

    int m_unk_4; // +0x4
    int m_unk_8; // +0x8
    int m_unk_C; // +0xC
    float m_unk_10; // +0x10
    float m_unk_14; // +0x14
    float m_unk_18; // +0x18
    float m_unk_1C; // +0x1C
    float m_unk_20; // +0x20
    float m_unk_24; // +0x24
};
}}

#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/ps/IParticleContext.h"

namespace glitch { namespace ps {
// size about 0x74 (never allocated alone), from glitch::ps::PEmitterModel<glitch::ps::SParticle>
template<typename T0> struct PEmitterModel : virtual glitch::ps::IParticleContext<T0> {
    enum PSEmitterType { PSEMITTER_TYPE_0 = 0 }; // values seen in the code, names unknown
    virtual ~PEmitterModel(); // slot +0x00
    HEADER_INLINE virtual void initPEmitterModel(); // slot +0x08 0x2e07ce
    virtual void initPPosition(__gnu_cxx::__normal_iterator<T0 *, std::vector<T0, glitch::core::SAllocator<T0> > >, __gnu_cxx::__normal_iterator<T0 *, std::vector<T0, glitch::core::SAllocator<T0> > >); // slot +0x0C 0x2e08b4

    HEADER_INLINE PEmitterModel(); // 0x2e587e

    glitch::ps::PDSphere *m_pdSphere; // +0x4
    int m_unk_8; // +0x8
    float m_unk_C; // +0xC
    float m_unk_10; // +0x10
    float m_unk_14; // +0x14
};
}}

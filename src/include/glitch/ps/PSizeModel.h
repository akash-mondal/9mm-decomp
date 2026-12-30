#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/ps/IParticleContext.h"

namespace glitch { namespace ps {
// size about 0x70 (never allocated alone), from glitch::ps::PSizeModel<glitch::ps::SParticle>
template<typename T0> struct PSizeModel : virtual glitch::ps::IParticleContext<T0> {
    virtual ~PSizeModel(); // slot +0x00
    HEADER_INLINE virtual void initPSizeModel(); // slot +0x08 0x2df9ee
    virtual void initPSize(typename glitch::ps::IParticleContext<T0>::ParticleItt, typename glitch::ps::IParticleContext<T0>::ParticleItt); // slot +0x0C 0x2e071c
    HEADER_INLINE virtual void applyPSize(typename glitch::ps::IParticleContext<T0>::ParticleItt, typename glitch::ps::IParticleContext<T0>::ParticleItt); // slot +0x10 0x2e069e

    HEADER_INLINE PSizeModel(); // 0x2e5546

    float m_unk_4; // +0x4
    float m_unk_8; // +0x8
    float m_unk_C; // +0xC
    float m_unk_10; // +0x10
};
}}

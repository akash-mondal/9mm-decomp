#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/ps/IParticleContext.h"

namespace glitch { namespace ps {
// size about 0x70 (never allocated alone), from glitch::ps::PGenerationModel<glitch::ps::SParticle>
template<typename T0> struct PGenerationModel : virtual glitch::ps::IParticleContext<T0> {
    virtual ~PGenerationModel(); // slot +0x00
    HEADER_INLINE virtual void initGenerationModel(); // slot +0x08 0x2e73e0
    virtual typename glitch::ps::IParticleContext<T0>::ParticleItt generateParticles(); // slot +0x0C 0x2e6e1e

    HEADER_INLINE PGenerationModel(); // 0x2e55f2

    float m_unk_4; // +0x4
    int m_unk_8; // +0x8
    float m_unk_C; // +0xC
    float m_unk_10; // +0x10
};
}}

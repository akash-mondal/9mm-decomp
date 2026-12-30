#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/ps/IParticleContext.h"

namespace glitch { namespace ps {
// size about 0x78 (never allocated alone), from glitch::ps::GNPSGenerationModel<glitch::ps::GNPSParticle>
template<typename T0> struct GNPSGenerationModel : virtual glitch::ps::IParticleContext<T0> {
    virtual ~GNPSGenerationModel(); // slot +0x00
    HEADER_INLINE virtual void initGenerationModel(); // slot +0x08 0x3cd6a8
    virtual typename glitch::ps::IParticleContext<T0>::ParticleItt generateParticles(); // slot +0x0C 0x3cda5a

    HEADER_INLINE GNPSGenerationModel(); // 0x3d13b6

    float m_unk_4; // +0x4
    float m_unk_8; // +0x8
    int m_unk_C; // +0xC
    int m_unk_10; // +0x10
    float m_unk_14; // +0x14
    float m_unk_18; // +0x18
};
}}

#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/ps/IParticleContext.h"

namespace glitch { namespace ps {
// size about 0x68 (never allocated alone), from glitch::ps::PLifeModel<glitch::ps::SParticle>
template<typename T0> struct PLifeModel : virtual glitch::ps::IParticleContext<T0> {
    virtual ~PLifeModel(); // slot +0x00
    HEADER_INLINE virtual void initPLifeModel(); // slot +0x08 0x2dfa8e
    virtual void initPLife(typename glitch::ps::IParticleContext<T0>::ParticleItt, typename glitch::ps::IParticleContext<T0>::ParticleItt); // slot +0x0C 0x2e0d10
    HEADER_INLINE virtual void applyPLife(typename glitch::ps::IParticleContext<T0>::ParticleItt, typename glitch::ps::IParticleContext<T0>::ParticleItt); // slot +0x10 0x2e05f8

    HEADER_INLINE PLifeModel(); // 0x2e54ea

    float m_unk_4; // +0x4
    float m_unk_8; // +0x8
};
}}

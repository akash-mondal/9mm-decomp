#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/core/vector3d.h"
#include "glitch/ps/IParticleContext.h"

namespace glitch { namespace ps {
// size about 0x84 (never allocated alone), from glitch::ps::PSpinModel<glitch::ps::SParticle>
template<typename T0> struct PSpinModel : virtual glitch::ps::IParticleContext<T0> {
    enum PSpinType { PSPIN_RANDOM, PSPIN_AXIS, PSPIN_DIRECTION }; // values seen in the code, names unknown
    virtual ~PSpinModel(); // slot +0x00
    HEADER_INLINE virtual void initPSpinModel(); // slot +0x08 0x2dfa74
    virtual void initPSpin(typename glitch::ps::IParticleContext<T0>::ParticleItt, typename glitch::ps::IParticleContext<T0>::ParticleItt); // slot +0x0C 0x2e0d8c
    HEADER_INLINE virtual void applyPSpin(typename glitch::ps::IParticleContext<T0>::ParticleItt, typename glitch::ps::IParticleContext<T0>::ParticleItt); // slot +0x10 0x2e0638

    HEADER_INLINE PSpinModel(); // 0x2e569e

    float m_unk_4; // +0x4
    float m_unk_8; // +0x8
    float m_unk_C; // +0xC
    float m_unk_10; // +0x10
    glitch::core::vector3df m_unk_14; // +0x14
    float m_unk_20; // +0x20
    PSpinType m_unk_24; // +0x24
};
}}

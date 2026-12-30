#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/ps/IParticleContext.h"

namespace glitch { namespace ps {
// size about 0x70 (never allocated alone), from glitch::ps::GNPSSizeModel<glitch::ps::GNPSParticle>
template<typename T0> struct GNPSSizeModel : virtual glitch::ps::IParticleContext<T0> {
    virtual ~GNPSSizeModel(); // slot +0x00
    HEADER_INLINE virtual void initPSizeModel(); // slot +0x08 0x3c994e
    virtual void initPSize(typename glitch::ps::IParticleContext<T0>::ParticleItt, typename glitch::ps::IParticleContext<T0>::ParticleItt); // slot +0x0C 0x3cc682
    HEADER_INLINE virtual void applyPSize(typename glitch::ps::IParticleContext<T0>::ParticleItt, typename glitch::ps::IParticleContext<T0>::ParticleItt); // slot +0x10 0x3cb32c

    HEADER_INLINE GNPSSizeModel(); // 0x3d1300

    float m_unk_4; // +0x4
    float m_unk_8; // +0x8
    int m_unk_C; // +0xC
    union {
        float m_scale; // +0x10
        glitch::collada::SAnimation *m_scaleTrack; // +0x10, when it changes over the life
    };
};
}}

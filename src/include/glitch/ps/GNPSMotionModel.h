#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/core/vector3d.h"
#include "glitch/ps/IParticleContext.h"

namespace glitch { namespace ps {
// size about 0x98 (never allocated alone), from glitch::ps::GNPSMotionModel<glitch::ps::GNPSParticle>
template<typename T0> struct GNPSMotionModel : virtual glitch::ps::IParticleContext<T0> {
    virtual ~GNPSMotionModel(); // slot +0x00
    HEADER_INLINE virtual void initPMotionModel(); // slot +0x08 0x3c99a4
    virtual void initPMotion(typename glitch::ps::IParticleContext<T0>::ParticleItt, typename glitch::ps::IParticleContext<T0>::ParticleItt); // slot +0x0C 0x3cfc86
    HEADER_INLINE virtual void applyPMotion(typename glitch::ps::IParticleContext<T0>::ParticleItt, typename glitch::ps::IParticleContext<T0>::ParticleItt); // slot +0x10 0x3cb8ea

    HEADER_INLINE GNPSMotionModel(); // 0x3d0de8

    glitch::core::vector3df m_unk_4; // +0x4
    glitch::core::vector3df m_unk_10; // +0x10
    float m_unk_1C; // +0x1C
    float m_unk_20; // +0x20
    int m_unk_24; // +0x24
    int m_unk_28; // +0x28
    union {
        float m_speedScale; // +0x2C
        glitch::collada::SAnimation *m_speedScaleTrack; // +0x2C, when it changes over the life
    };
    union {
        float m_motionRandomScale; // +0x30
        glitch::collada::SAnimation *m_motionRandomScaleTrack; // +0x30, when it changes over the life
    };
    float m_unk_34; // +0x34
    float m_unk_38; // +0x38
};
}}

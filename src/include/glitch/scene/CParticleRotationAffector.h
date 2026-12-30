#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/core/vector3d.h"
#include "glitch/scene/IParticleRotationAffector.h"

namespace glitch { namespace scene {
// size 0x2C
struct CParticleRotationAffector : glitch::scene::IParticleRotationAffector {
    HEADER_INLINE virtual ~CParticleRotationAffector(); // slot +0x08 0x347322
    virtual void affect(unsigned int, glitch::scene::SParticle *, unsigned int); // slot +0x10 0x34705c
    HEADER_INLINE virtual void setPivotPoint(const glitch::core::vector3df &); // slot +0x24 0x34719c
    HEADER_INLINE virtual void setSpeed(const glitch::core::vector3df &); // slot +0x28 0x347180
    HEADER_INLINE virtual const glitch::core::vector3df &getPivotPoint() const; // slot +0x2C 0x347168
    HEADER_INLINE virtual const glitch::core::vector3df &getSpeed() const; // slot +0x30 0x347174

    CParticleRotationAffector(const glitch::core::vector3df & = core::vector3df(5.0f, 5.0f, 5.0f), const glitch::core::vector3df & = core::vector3df()); // 0x346fb2

    glitch::core::vector3df m_pivotPoint; // +0x8
    glitch::core::vector3df m_speed; // +0x14
    unsigned int m_unk_20; // +0x20
};
}}
SIZE_IS(glitch::scene::CParticleRotationAffector, 0x2C);
AT(glitch::scene::CParticleRotationAffector, m_pivotPoint, 0x8);
AT(glitch::scene::CParticleRotationAffector, m_unk_20, 0x20);

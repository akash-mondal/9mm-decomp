#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/core/vector3d.h"
#include "glitch/scene/IParticleGravityAffector.h"

namespace glitch { namespace scene {
// size 0x20
struct CParticleGravityAffector : glitch::scene::IParticleGravityAffector {
    virtual void serializeAttributes(glitch::io::IAttributes *, glitch::io::SAttributeReadWriteOptions *) const; // slot +0x00 0x3453fe
    virtual ~CParticleGravityAffector(); // slot +0x08 0x34587e
    virtual void affect(unsigned int, glitch::scene::SParticle *, unsigned int); // slot +0x10 0x34545a
    virtual int deserializeAttributes(int, glitch::io::IAttributes *, glitch::io::SAttributeReadWriteOptions *); // slot +0x1C 0x34552e
    virtual void setTimeForceLost(float); // slot +0x24 0x3456e4
    virtual void setGravity(const glitch::core::vector3df &); // slot +0x28 0x34570a
    virtual float getTimeForceLost() const; // slot +0x2C 0x3456f2
    virtual const glitch::core::vector3df &getGravity() const; // slot +0x30 0x3456fe

    CParticleGravityAffector(const glitch::core::vector3df &, unsigned int); // 0x34562e

    float m_timeForceLost; // +0x8
    glitch::core::vector3df m_gravity; // +0xC
};
}}
SIZE_IS(glitch::scene::CParticleGravityAffector, 0x20);
AT(glitch::scene::CParticleGravityAffector, m_timeForceLost, 0x8);
AT(glitch::scene::CParticleGravityAffector, m_gravity, 0xC);

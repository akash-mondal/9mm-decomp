#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/scene/IParticleAffector.h"

namespace glitch { namespace scene {
// size about 0x10 (never allocated alone)
struct IParticleGravityAffector : glitch::scene::IParticleAffector {
    HEADER_INLINE virtual ~IParticleGravityAffector(); // slot +0x08 0x3457dc
    HEADER_INLINE virtual int getType() const; // slot +0x20 0x3456da
    virtual void setTimeForceLost(float) = 0; // slot +0x24
    virtual void setGravity(const glitch::core::vector3df &) = 0; // slot +0x28
    virtual float getTimeForceLost() const = 0; // slot +0x2C
    virtual const glitch::core::vector3df &getGravity() const = 0; // slot +0x30
};
}}
SIZE_IS(glitch::scene::IParticleGravityAffector, 0x10); // estimated

#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/scene/IParticleAffector.h"

namespace glitch { namespace scene {
// size about 0x10 (never allocated alone)
struct IParticleRotationAffector : glitch::scene::IParticleAffector {
    HEADER_INLINE virtual ~IParticleRotationAffector(); // slot +0x08 0x347280
    HEADER_INLINE virtual int getType() const; // slot +0x20 0x34715e
    virtual void setPivotPoint(const glitch::core::vector3df &) = 0; // slot +0x24
    virtual void setSpeed(const glitch::core::vector3df &) = 0; // slot +0x28
    virtual const glitch::core::vector3df &getPivotPoint() const = 0; // slot +0x2C
    virtual const glitch::core::vector3df &getSpeed() const = 0; // slot +0x30
};
}}
SIZE_IS(glitch::scene::IParticleRotationAffector, 0x10); // estimated

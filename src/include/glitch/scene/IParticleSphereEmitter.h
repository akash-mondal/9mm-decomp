#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/scene/IParticleEmitter.h"

namespace glitch { namespace scene {
// size about 0xC (never allocated alone)
struct IParticleSphereEmitter : glitch::scene::IParticleEmitter {
    HEADER_INLINE virtual ~IParticleSphereEmitter(); // slot +0x08 0x3486d6
    HEADER_INLINE virtual int getType() const; // slot +0x40 0x3480ae
    virtual void setCenter(const glitch::core::vector3df &) = 0; // slot +0x44
    virtual void setRadius(float) = 0; // slot +0x48
    virtual const glitch::core::vector3df &getCenter() const = 0; // slot +0x4C
    virtual float getRadius() const = 0; // slot +0x50
};
}}
SIZE_IS(glitch::scene::IParticleSphereEmitter, 0xC); // estimated

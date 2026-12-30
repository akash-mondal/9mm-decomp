#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/scene/IParticleEmitter.h"

namespace glitch { namespace scene {
// size about 0xC (never allocated alone)
struct IParticleRingEmitter : glitch::scene::IParticleEmitter {
    HEADER_INLINE virtual ~IParticleRingEmitter(); // slot +0x08 0x346e80
    HEADER_INLINE virtual int getType() const; // slot +0x40 0x346cac
    virtual void setCenter(const glitch::core::vector3df &) = 0; // slot +0x44
    virtual void setRadius(float) = 0; // slot +0x48
    virtual void setRingThickness(float) = 0; // slot +0x4C
    virtual const glitch::core::vector3df &getCenter() const = 0; // slot +0x50
    virtual float getRadius() const = 0; // slot +0x54
    virtual float getRingThickness() const = 0; // slot +0x58
};
}}
SIZE_IS(glitch::scene::IParticleRingEmitter, 0xC); // estimated

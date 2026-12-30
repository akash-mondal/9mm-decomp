#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/scene/IParticleEmitter.h"

namespace glitch { namespace scene {
// size about 0xC (never allocated alone)
struct IParticleCylinderEmitter : glitch::scene::IParticleEmitter {
    HEADER_INLINE virtual ~IParticleCylinderEmitter(); // slot +0x08 0x344df4
    HEADER_INLINE virtual int getType() const; // slot +0x40 0x344c3c
    virtual void setCenter(const glitch::core::vector3df &) = 0; // slot +0x44
    virtual void setNormal(const glitch::core::vector3df &) = 0; // slot +0x48
    virtual void setRadius(float) = 0; // slot +0x4C
    virtual void setLength(float) = 0; // slot +0x50
    virtual void setOutlineOnly(bool = true) = 0; // slot +0x54
    virtual const glitch::core::vector3df &getCenter() const = 0; // slot +0x58
    virtual const glitch::core::vector3df &getNormal() const = 0; // slot +0x5C
    virtual float getRadius() const = 0; // slot +0x60
    virtual float getLength() const = 0; // slot +0x64
    virtual bool getOutlineOnly() const = 0; // slot +0x68
};
}}
SIZE_IS(glitch::scene::IParticleCylinderEmitter, 0xC); // estimated

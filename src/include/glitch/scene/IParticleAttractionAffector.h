#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/scene/IParticleAffector.h"

namespace glitch { namespace scene {
// size about 0x10 (never allocated alone)
struct IParticleAttractionAffector : glitch::scene::IParticleAffector {
    HEADER_INLINE virtual ~IParticleAttractionAffector(); // slot +0x08 0x343776
    HEADER_INLINE virtual int getType() const; // slot +0x20 0x34360c
    virtual void setPoint(const glitch::core::vector3df &) = 0; // slot +0x24
    virtual void setAttract(bool) = 0; // slot +0x28
    virtual void setAffectX(bool) = 0; // slot +0x2C
    virtual void setAffectY(bool) = 0; // slot +0x30
    virtual void setAffectZ(bool) = 0; // slot +0x34
    virtual const glitch::core::vector3df &getPoint() const = 0; // slot +0x38
    virtual bool getAttract() const = 0; // slot +0x3C
    virtual bool getAffectX() const = 0; // slot +0x40
    virtual bool getAffectY() const = 0; // slot +0x44
    virtual bool getAffectZ() const = 0; // slot +0x48
};
}}
SIZE_IS(glitch::scene::IParticleAttractionAffector, 0x10); // estimated

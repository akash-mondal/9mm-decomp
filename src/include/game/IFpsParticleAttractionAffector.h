#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/IFpsParticleAffector.h"

// size about 0x10 (never allocated alone)
struct IFpsParticleAttractionAffector : IFpsParticleAffector {
    HEADER_INLINE virtual ~IFpsParticleAttractionAffector(); // slot +0x08 0x12087c
    HEADER_INLINE virtual int getType() const; // slot +0x20 0x1205c0
    virtual void setPoint(const glitch::core::vector3df &) = 0; // slot +0x2C
    virtual void setAttract(bool) = 0; // slot +0x30
    virtual void setAffectX(bool) = 0; // slot +0x34
    virtual void setAffectY(bool) = 0; // slot +0x38
    virtual void setAffectZ(bool) = 0; // slot +0x3C
    virtual const glitch::core::vector3df &getPoint() const = 0; // slot +0x40
    virtual bool getAttract() const = 0; // slot +0x44
    virtual bool getAffectX() const = 0; // slot +0x48
    virtual bool getAffectY() const = 0; // slot +0x4C
    virtual bool getAffectZ() const = 0; // slot +0x50
};
SIZE_IS(IFpsParticleAttractionAffector, 0x10); // estimated

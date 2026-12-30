#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/IFpsParticleAffector.h"

// size about 0x10 (never allocated alone)
struct IFpsParticleRotationAffector : IFpsParticleAffector {
    HEADER_INLINE virtual ~IFpsParticleRotationAffector(); // slot +0x08 0x122f94
    HEADER_INLINE virtual int getType() const; // slot +0x20 0x122e04
    virtual void setPivotPoint(const glitch::core::vector3df &) = 0; // slot +0x2C
    virtual void setMinSpeed(const glitch::core::vector3df &) = 0; // slot +0x30
    virtual void setMaxSpeed(const glitch::core::vector3df &) = 0; // slot +0x34
    virtual void setStartTimePercent(float) = 0; // slot +0x38
    virtual void setEndTimePercent(float) = 0; // slot +0x3C
    virtual const glitch::core::vector3df &getPivotPoint() const = 0; // slot +0x40
    virtual const glitch::core::vector3df &getMinSpeed() const = 0; // slot +0x44
    virtual const glitch::core::vector3df &getMaxSpeed() const = 0; // slot +0x48
    virtual float getStartTimePercent() const = 0; // slot +0x4C
    virtual float getEndTimePercent() const = 0; // slot +0x50
};
SIZE_IS(IFpsParticleRotationAffector, 0x10); // estimated

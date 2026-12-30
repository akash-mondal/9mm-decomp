#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/IFpsParticleAffector.h"

// size about 0x10 (never allocated alone)
struct IFpsParticleGravityAffector : IFpsParticleAffector {
    HEADER_INLINE virtual ~IFpsParticleGravityAffector(); // slot +0x08 0x1225fe
    HEADER_INLINE virtual int getType() const; // slot +0x20 0x1224be
    virtual void setStartTimePercent(float) = 0; // slot +0x2C
    virtual void setEndTimePercent(float) = 0; // slot +0x30
    virtual void setGravity(const glitch::core::vector3df &) = 0; // slot +0x34
    virtual float getStartTimePercent() const = 0; // slot +0x38
    virtual float getEndTimePercent() const = 0; // slot +0x3C
    virtual const glitch::core::vector3df &getGravity() const = 0; // slot +0x40
};
SIZE_IS(IFpsParticleGravityAffector, 0x10); // estimated

#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/IFpsParticleAffector.h"

// size about 0x10 (never allocated alone)
struct IFpsParticleSpinAffector : IFpsParticleAffector {
    HEADER_INLINE virtual ~IFpsParticleSpinAffector(); // slot +0x08 0x123c10
    HEADER_INLINE virtual int getType() const; // slot +0x20 0x123ac4
    virtual void setMinSpin(int) = 0; // slot +0x2C
    virtual void setMaxSpin(int) = 0; // slot +0x30
    virtual void setStartTimePercent(float) = 0; // slot +0x34
    virtual void setEndTimePercent(float) = 0; // slot +0x38
    virtual int getMinSpin() const = 0; // slot +0x3C
    virtual int getMaxSpin() const = 0; // slot +0x40
    virtual float getStartTimePercent() const = 0; // slot +0x44
    virtual float getEndTimePercent() const = 0; // slot +0x48
};
SIZE_IS(IFpsParticleSpinAffector, 0x10); // estimated

#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/IFpsParticleAffector.h"

// size about 0x10 (never allocated alone)
struct IFpsParticleSizeAffector : IFpsParticleAffector {
    HEADER_INLINE virtual ~IFpsParticleSizeAffector(); // slot +0x08 0x123614
    HEADER_INLINE virtual int getType() const; // slot +0x20 0x1234ae
    virtual void setTargetWidth(float) = 0; // slot +0x2C
    virtual void setTargetHeight(float) = 0; // slot +0x30
    virtual void setVariation(int) = 0; // slot +0x34
    virtual void setStartTimePercent(float) = 0; // slot +0x38
    virtual void setEndTimePercent(float) = 0; // slot +0x3C
    virtual float getTargetWidth() const = 0; // slot +0x40
    virtual float getTargetHeight() const = 0; // slot +0x44
    virtual int getVariation() const = 0; // slot +0x48
    virtual float getStartTimePercent() const = 0; // slot +0x4C
    virtual float getEndTimePercent() const = 0; // slot +0x50
};
SIZE_IS(IFpsParticleSizeAffector, 0x10); // estimated

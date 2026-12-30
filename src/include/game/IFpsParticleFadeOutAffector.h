#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/IFpsParticleAffector.h"

// size about 0x10 (never allocated alone)
struct IFpsParticleFadeOutAffector : IFpsParticleAffector {
    virtual int getType() const { return 2; } // slot +0x20 0x121ec4
    virtual void setTargetColor(const glitch::video::SColor &) = 0; // slot +0x2C
    virtual void setStartTimePercent(float) = 0; // slot +0x30
    virtual void setEndTimePercent(float) = 0; // slot +0x34
    virtual const glitch::video::SColor &getTargetColor() const = 0; // slot +0x38
    virtual float getStartTimePercent() const = 0; // slot +0x3C
    virtual float getEndTimePercent() const = 0; // slot +0x40
};
SIZE_IS(IFpsParticleFadeOutAffector, 0x10); // estimated

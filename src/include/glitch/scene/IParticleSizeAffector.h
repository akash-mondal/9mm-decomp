#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/scene/IParticleAffector.h"

namespace glitch { namespace scene {
// size about 0x10 (never allocated alone)
struct IParticleSizeAffector : glitch::scene::IParticleAffector {
    HEADER_INLINE virtual ~IParticleSizeAffector(); // slot +0x08 0x3478fc
    HEADER_INLINE virtual int getType() const; // slot +0x20 0x3477d4
    virtual void setTargetSize(float) = 0; // slot +0x24
    virtual void setVariation(float) = 0; // slot +0x28
    virtual void setGrowForTime(float) = 0; // slot +0x2C
    virtual void setFadeForTime(float) = 0; // slot +0x30
    virtual float getTargetSize() const = 0; // slot +0x34
    virtual float getVariation() const = 0; // slot +0x38
    virtual float getGrowForTime() const = 0; // slot +0x3C
    virtual float getFadeForTime() const = 0; // slot +0x40
};
}}
SIZE_IS(glitch::scene::IParticleSizeAffector, 0x10); // estimated

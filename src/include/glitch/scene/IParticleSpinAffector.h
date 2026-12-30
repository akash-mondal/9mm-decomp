#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/scene/IParticleAffector.h"

namespace glitch { namespace scene {
// size about 0x10 (never allocated alone)
struct IParticleSpinAffector : glitch::scene::IParticleAffector {
    HEADER_INLINE virtual ~IParticleSpinAffector(); // slot +0x08 0x348dba
    HEADER_INLINE virtual int getType() const; // slot +0x20 0x348bb2
    virtual void setSpinTime(float) = 0; // slot +0x24
    virtual void setVariation(float) = 0; // slot +0x28
    virtual float getSpinTime() const = 0; // slot +0x2C
    virtual float getVariation() const = 0; // slot +0x30
};
}}
SIZE_IS(glitch::scene::IParticleSpinAffector, 0x10); // estimated

#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/scene/IParticleAffector.h"

namespace glitch { namespace scene {
// size about 0x10 (never allocated alone)
struct IParticleFadeOutAffector : glitch::scene::IParticleAffector {
    HEADER_INLINE virtual ~IParticleFadeOutAffector(); // slot +0x08 0x3452e0
    HEADER_INLINE virtual int getType() const; // slot +0x20 0x3451ea
    virtual void setTargetColor(const glitch::video::SColor &) = 0; // slot +0x24
    virtual void setFadeOutTime(float) = 0; // slot +0x28
    virtual const glitch::video::SColor &getTargetColor() const = 0; // slot +0x2C
    virtual float getFadeOutTime() const = 0; // slot +0x30
};
}}
SIZE_IS(glitch::scene::IParticleFadeOutAffector, 0x10); // estimated

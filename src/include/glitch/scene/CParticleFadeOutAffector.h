#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/video/SColor.h"
#include "glitch/scene/IParticleFadeOutAffector.h"

namespace glitch { namespace scene {
// size 0x18
struct CParticleFadeOutAffector : glitch::scene::IParticleFadeOutAffector {
    virtual void serializeAttributes(glitch::io::IAttributes *, glitch::io::SAttributeReadWriteOptions *) const; // slot +0x00 0x344ffe
    HEADER_INLINE virtual ~CParticleFadeOutAffector(); // slot +0x08 0x345382
    virtual void affect(unsigned int, glitch::scene::SParticle *, unsigned int); // slot +0x10 0x344f84
    virtual int deserializeAttributes(int, glitch::io::IAttributes *, glitch::io::SAttributeReadWriteOptions *); // slot +0x1C 0x34505a
    HEADER_INLINE virtual void setTargetColor(const glitch::video::SColor &); // slot +0x24 0x3451f4
    HEADER_INLINE virtual void setFadeOutTime(float); // slot +0x28 0x345204
    HEADER_INLINE virtual const glitch::video::SColor &getTargetColor() const; // slot +0x2C 0x345212
    HEADER_INLINE virtual float getFadeOutTime() const; // slot +0x30 0x34521e

    CParticleFadeOutAffector(const glitch::video::SColor &, unsigned int); // 0x34513c

    glitch::video::SColor m_targetColor; // +0x5
    float m_fadeOutTime; // +0xC
};
}}
SIZE_IS(glitch::scene::CParticleFadeOutAffector, 0x18);
AT(glitch::scene::CParticleFadeOutAffector, m_fadeOutTime, 0xC);

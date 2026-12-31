#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/scene/IParticleSizeAffector.h"

namespace glitch { namespace scene {
// size 0x20
struct CParticleSizeAffector : glitch::scene::IParticleSizeAffector {
    virtual void serializeAttributes(glitch::io::IAttributes *, glitch::io::SAttributeReadWriteOptions *) const; // slot +0x00 0x34739e
    HEADER_INLINE virtual ~CParticleSizeAffector() HEADER_EMPTY_BODY // slot +0x08 0x34799e
    virtual void affect(unsigned int, glitch::scene::SParticle *, unsigned int); // slot +0x10 0x3475dc
    virtual int deserializeAttributes(int, glitch::io::IAttributes *, glitch::io::SAttributeReadWriteOptions *); // slot +0x1C 0x347430
    HEADER_INLINE virtual void setTargetSize(float); // slot +0x24 0x3477de
    HEADER_INLINE virtual void setVariation(float); // slot +0x28 0x3477ec
    HEADER_INLINE virtual void setGrowForTime(float); // slot +0x2C 0x3477fa
    HEADER_INLINE virtual void setFadeForTime(float); // slot +0x30 0x347808
    HEADER_INLINE virtual float getTargetSize() const; // slot +0x34 0x347816
    HEADER_INLINE virtual float getVariation() const; // slot +0x38 0x347822
    HEADER_INLINE virtual float getGrowForTime() const; // slot +0x3C 0x34782e
    HEADER_INLINE virtual float getFadeForTime() const; // slot +0x40 0x34783a

    CParticleSizeAffector(float, float, unsigned int, unsigned int); // 0x34770e

    float m_targetSize; // +0x8
    float m_variation; // +0xC
    float m_growForTime; // +0x10
    float m_fadeForTime; // +0x14
};
}}
SIZE_IS(glitch::scene::CParticleSizeAffector, 0x20);
AT(glitch::scene::CParticleSizeAffector, m_targetSize, 0x8);
AT(glitch::scene::CParticleSizeAffector, m_fadeForTime, 0x14);

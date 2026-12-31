#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/scene/IParticleSpinAffector.h"

namespace glitch { namespace scene {
// size 0x18
struct CParticleSpinAffector : glitch::scene::IParticleSpinAffector {
    virtual void serializeAttributes(glitch::io::IAttributes *, glitch::io::SAttributeReadWriteOptions *) const; // slot +0x00 0x348866
    HEADER_INLINE virtual ~CParticleSpinAffector() HEADER_EMPTY_BODY // slot +0x08 0x348e5c
    virtual void affect(unsigned int, glitch::scene::SParticle *, unsigned int); // slot +0x10 0x348a00
    virtual int deserializeAttributes(int, glitch::io::IAttributes *, glitch::io::SAttributeReadWriteOptions *); // slot +0x1C 0x3488d4
    HEADER_INLINE virtual void setSpinTime(float); // slot +0x24 0x348bbc
    HEADER_INLINE virtual void setVariation(float); // slot +0x28 0x348c10
    HEADER_INLINE virtual float getSpinTime() const; // slot +0x2C 0x348c1e
    HEADER_INLINE virtual float getVariation() const; // slot +0x30 0x348c52

    CParticleSpinAffector(unsigned int, float); // 0x348afc

    unsigned int m_unk_8; // +0x8
    float m_variation; // +0xC
};
}}
SIZE_IS(glitch::scene::CParticleSpinAffector, 0x18);
AT(glitch::scene::CParticleSpinAffector, m_unk_8, 0x8);
AT(glitch::scene::CParticleSpinAffector, m_variation, 0xC);

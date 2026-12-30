#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/core/vector3d.h"
#include "glitch/scene/IParticleAttractionAffector.h"

namespace glitch { namespace scene {
// size 0x28
struct CParticleAttractionAffector : glitch::scene::IParticleAttractionAffector {
    HEADER_INLINE virtual ~CParticleAttractionAffector(); // slot +0x08 0x343818
    virtual void affect(unsigned int, glitch::scene::SParticle *, unsigned int); // slot +0x10 0x3434f6
    HEADER_INLINE virtual void setPoint(const glitch::core::vector3df &); // slot +0x24 0x3436a4
    HEADER_INLINE virtual void setAttract(bool); // slot +0x28 0x343624
    HEADER_INLINE virtual void setAffectX(bool); // slot +0x2C 0x343632
    HEADER_INLINE virtual void setAffectY(bool); // slot +0x30 0x343640
    HEADER_INLINE virtual void setAffectZ(bool); // slot +0x34 0x34364e
    HEADER_INLINE virtual const glitch::core::vector3df &getPoint() const; // slot +0x38 0x34365c
    HEADER_INLINE virtual bool getAttract() const; // slot +0x3C 0x343674
    HEADER_INLINE virtual bool getAffectX() const; // slot +0x40 0x343680
    HEADER_INLINE virtual bool getAffectY() const; // slot +0x44 0x34368c
    HEADER_INLINE virtual bool getAffectZ() const; // slot +0x48 0x343698
    HEADER_INLINE virtual void setSpeed(float); // slot +0x4C 0x343616
    HEADER_INLINE virtual float getSpeed() const; // slot +0x50 0x343668

    CParticleAttractionAffector(const glitch::core::vector3df & = core::vector3df(), float = 1.0f, bool = true, bool = true, bool = true, bool = true); // 0x343444

    glitch::core::vector3df m_point; // +0x8
    float m_speed; // +0x14
    bool m_affectX; // +0x18
    bool m_affectY; // +0x19
    bool m_affectZ; // +0x1A
    bool m_attract; // +0x1B
    unsigned int m_unk_1C; // +0x1C
};
}}
SIZE_IS(glitch::scene::CParticleAttractionAffector, 0x28);
AT(glitch::scene::CParticleAttractionAffector, m_point, 0x8);
AT(glitch::scene::CParticleAttractionAffector, m_affectY, 0x19);
AT(glitch::scene::CParticleAttractionAffector, m_unk_1C, 0x1C);

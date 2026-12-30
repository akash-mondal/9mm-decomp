#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/video/SColor.h"
#include "glitch/core/aabbox3d.h"
#include "glitch/core/vector3d.h"
#include "glitch/scene/IParticleBoxEmitter.h"

namespace glitch { namespace scene {
// size 0x60
struct CParticleBoxEmitter : glitch::scene::IParticleBoxEmitter {
    virtual void serializeAttributes(glitch::io::IAttributes *, glitch::io::SAttributeReadWriteOptions *) const; // slot +0x00 0x343894
    HEADER_INLINE virtual ~CParticleBoxEmitter(); // slot +0x08 0x344522
    virtual int emitt(unsigned int, unsigned int, glitch::scene::SParticle *&); // slot +0x10 0x343d70
    HEADER_INLINE virtual void setDirection(const glitch::core::vector3df &); // slot +0x14 0x3443a4
    HEADER_INLINE virtual void setMinParticlesPerSecond(unsigned int); // slot +0x18 0x3442ce
    HEADER_INLINE virtual void setMaxParticlesPerSecond(unsigned int); // slot +0x1C 0x3442dc
    HEADER_INLINE virtual void setMinStartColor(const glitch::video::SColor &); // slot +0x20 0x3442ea
    HEADER_INLINE virtual void setMaxStartColor(const glitch::video::SColor &); // slot +0x24 0x3442fa
    HEADER_INLINE virtual const glitch::core::vector3df &getDirection() const; // slot +0x28 0x344338
    HEADER_INLINE virtual unsigned int getMinParticlesPerSecond() const; // slot +0x2C 0x344344
    HEADER_INLINE virtual unsigned int getMaxParticlesPerSecond() const; // slot +0x30 0x344350
    HEADER_INLINE virtual const glitch::video::SColor &getMinStartColor() const; // slot +0x34 0x34435c
    HEADER_INLINE virtual const glitch::video::SColor &getMaxStartColor() const; // slot +0x38 0x344368
    virtual int deserializeAttributes(int, glitch::io::IAttributes *, glitch::io::SAttributeReadWriteOptions *); // slot +0x3C 0x343a0e
    HEADER_INLINE virtual void setBox(const glitch::core::aabbox3df &); // slot +0x44 0x34430a
    HEADER_INLINE virtual const glitch::core::aabbox3df &getBox() const; // slot +0x48 0x344374
    HEADER_INLINE virtual unsigned int getMinLifeTime() const; // slot +0x4C 0x344380
    HEADER_INLINE virtual unsigned int getMaxLifeTime() const; // slot +0x50 0x34438c
    HEADER_INLINE virtual int getMaxAngleDegrees() const; // slot +0x54 0x344398

    CParticleBoxEmitter(const glitch::core::aabbox3df &, const glitch::core::vector3df &, unsigned int, unsigned int, glitch::video::SColor, glitch::video::SColor, unsigned int, unsigned int, int); // 0x343c72

    std::vector<glitch::scene::SParticle, glitch::core::SAllocator<glitch::scene::SParticle> > m_unk_4; // +0x4
    glitch::core::aabbox3df m_box; // +0x10
    glitch::core::vector3df m_direction; // +0x28
    unsigned int m_minParticlesPerSecond; // +0x34
    unsigned int m_maxParticlesPerSecond; // +0x38
    glitch::video::SColor m_minStartColor; // +0x3C
    glitch::video::SColor m_maxStartColor; // +0x40
    unsigned int m_minLifeTime; // +0x44
    unsigned int m_maxLifeTime; // +0x48
    unsigned int m_unk_4C; // +0x4C
    unsigned int m_unk_50; // +0x50
    int m_maxAngleDegrees; // +0x54
};
}}
SIZE_IS(glitch::scene::CParticleBoxEmitter, 0x60);
AT(glitch::scene::CParticleBoxEmitter, m_unk_4, 0x4);
AT(glitch::scene::CParticleBoxEmitter, m_maxStartColor, 0x40);
AT(glitch::scene::CParticleBoxEmitter, m_maxAngleDegrees, 0x54);

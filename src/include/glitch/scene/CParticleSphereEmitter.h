#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/video/SColor.h"
#include "glitch/core/vector3d.h"
#include "glitch/scene/IParticleSphereEmitter.h"

namespace glitch { namespace scene {
// size 0x58
struct CParticleSphereEmitter : glitch::scene::IParticleSphereEmitter {
    HEADER_INLINE virtual ~CParticleSphereEmitter(); // slot +0x08 0x348782
    virtual int emitt(unsigned int, unsigned int, glitch::scene::SParticle *&); // slot +0x10 0x347b10
    HEADER_INLINE virtual void setDirection(const glitch::core::vector3df &); // slot +0x14 0x348196
    HEADER_INLINE virtual void setMinParticlesPerSecond(unsigned int); // slot +0x18 0x3480b8
    HEADER_INLINE virtual void setMaxParticlesPerSecond(unsigned int); // slot +0x1C 0x3480c6
    HEADER_INLINE virtual void setMinStartColor(const glitch::video::SColor &); // slot +0x20 0x3480d4
    HEADER_INLINE virtual void setMaxStartColor(const glitch::video::SColor &); // slot +0x24 0x3480e4
    HEADER_INLINE virtual const glitch::core::vector3df &getDirection() const; // slot +0x28 0x348102
    HEADER_INLINE virtual unsigned int getMinParticlesPerSecond() const; // slot +0x2C 0x34810e
    HEADER_INLINE virtual unsigned int getMaxParticlesPerSecond() const; // slot +0x30 0x34811a
    HEADER_INLINE virtual const glitch::video::SColor &getMinStartColor() const; // slot +0x34 0x348126
    HEADER_INLINE virtual const glitch::video::SColor &getMaxStartColor() const; // slot +0x38 0x348132
    HEADER_INLINE virtual void setCenter(const glitch::core::vector3df &); // slot +0x44 0x34817a
    HEADER_INLINE virtual void setRadius(float); // slot +0x48 0x3480f4
    HEADER_INLINE virtual const glitch::core::vector3df &getCenter() const; // slot +0x4C 0x34813e
    HEADER_INLINE virtual float getRadius() const; // slot +0x50 0x34814a
    HEADER_INLINE virtual unsigned int getMinLifeTime() const; // slot +0x54 0x348156
    HEADER_INLINE virtual unsigned int getMaxLifeTime() const; // slot +0x58 0x348162
    HEADER_INLINE virtual int getMaxAngleDegrees() const; // slot +0x5C 0x34816e

    CParticleSphereEmitter(const glitch::core::vector3df &, float, const glitch::core::vector3df &, unsigned int, unsigned int, const glitch::video::SColor &, const glitch::video::SColor &, unsigned int, unsigned int, int); // 0x347a1a

    std::vector<glitch::scene::SParticle, glitch::core::SAllocator<glitch::scene::SParticle> > m_unk_4; // +0x4
    glitch::core::vector3df m_center; // +0x10
    float m_radius; // +0x1C
    glitch::core::vector3df m_direction; // +0x20
    unsigned int m_minParticlesPerSecond; // +0x2C
    unsigned int m_maxParticlesPerSecond; // +0x30
    glitch::video::SColor m_minStartColor; // +0x34
    glitch::video::SColor m_maxStartColor; // +0x38
    unsigned int m_minLifeTime; // +0x3C
    unsigned int m_maxLifeTime; // +0x40
    unsigned int m_unk_44; // +0x44
    unsigned int m_unk_48; // +0x48
    int m_maxAngleDegrees; // +0x4C
};
}}
SIZE_IS(glitch::scene::CParticleSphereEmitter, 0x58);
AT(glitch::scene::CParticleSphereEmitter, m_unk_4, 0x4);
AT(glitch::scene::CParticleSphereEmitter, m_minStartColor, 0x34);
AT(glitch::scene::CParticleSphereEmitter, m_maxAngleDegrees, 0x4C);

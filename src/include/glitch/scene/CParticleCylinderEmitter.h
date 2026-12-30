#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/video/SColor.h"
#include "glitch/core/vector3d.h"
#include "glitch/scene/IParticleCylinderEmitter.h"

namespace glitch { namespace scene {
// size 0x6C
struct CParticleCylinderEmitter : glitch::scene::IParticleCylinderEmitter {
    HEADER_INLINE virtual ~CParticleCylinderEmitter(); // slot +0x08 0x344ea0
    virtual int emitt(unsigned int, unsigned int, glitch::scene::SParticle *&); // slot +0x10 0x3446c0
    HEADER_INLINE virtual void setDirection(const glitch::core::vector3df &); // slot +0x14 0x344d48
    HEADER_INLINE virtual void setMinParticlesPerSecond(unsigned int); // slot +0x18 0x344c70
    HEADER_INLINE virtual void setMaxParticlesPerSecond(unsigned int); // slot +0x1C 0x344c7e
    HEADER_INLINE virtual void setMinStartColor(const glitch::video::SColor &); // slot +0x20 0x344c8c
    HEADER_INLINE virtual void setMaxStartColor(const glitch::video::SColor &); // slot +0x24 0x344c9c
    HEADER_INLINE virtual const glitch::core::vector3df &getDirection() const; // slot +0x28 0x344ce8
    HEADER_INLINE virtual unsigned int getMinParticlesPerSecond() const; // slot +0x2C 0x344cf4
    HEADER_INLINE virtual unsigned int getMaxParticlesPerSecond() const; // slot +0x30 0x344d00
    HEADER_INLINE virtual const glitch::video::SColor &getMinStartColor() const; // slot +0x34 0x344d0c
    HEADER_INLINE virtual const glitch::video::SColor &getMaxStartColor() const; // slot +0x38 0x344d18
    HEADER_INLINE virtual void setCenter(const glitch::core::vector3df &); // slot +0x44 0x344d80
    HEADER_INLINE virtual void setNormal(const glitch::core::vector3df &); // slot +0x48 0x344d64
    HEADER_INLINE virtual void setRadius(float); // slot +0x4C 0x344c46
    HEADER_INLINE virtual void setLength(float); // slot +0x50 0x344c54
    HEADER_INLINE virtual void setOutlineOnly(bool); // slot +0x54 0x344c62
    HEADER_INLINE virtual const glitch::core::vector3df &getCenter() const; // slot +0x58 0x344cac
    HEADER_INLINE virtual const glitch::core::vector3df &getNormal() const; // slot +0x5C 0x344cb8
    HEADER_INLINE virtual float getRadius() const; // slot +0x60 0x344cc4
    HEADER_INLINE virtual float getLength() const; // slot +0x64 0x344cd0
    HEADER_INLINE virtual bool getOutlineOnly() const; // slot +0x68 0x344cdc
    HEADER_INLINE virtual unsigned int getMinLifeTime() const; // slot +0x6C 0x344d24
    HEADER_INLINE virtual unsigned int getMaxLifeTime() const; // slot +0x70 0x344d30
    HEADER_INLINE virtual int getMaxAngleDegrees() const; // slot +0x74 0x344d3c

    CParticleCylinderEmitter(const glitch::core::vector3df &, float, const glitch::core::vector3df &, float, bool, const glitch::core::vector3df &, unsigned int, unsigned int, const glitch::video::SColor &, const glitch::video::SColor &, unsigned int, unsigned int, int); // 0x3445a8

    std::vector<glitch::scene::SParticle, glitch::core::SAllocator<glitch::scene::SParticle> > m_unk_4; // +0x4
    glitch::core::vector3df m_center; // +0x10
    glitch::core::vector3df m_normal; // +0x1C
    float m_radius; // +0x28
    float m_length; // +0x2C
    bool m_outlineOnly; // +0x30
    glitch::core::vector3df m_direction; // +0x34
    unsigned int m_minParticlesPerSecond; // +0x40
    unsigned int m_maxParticlesPerSecond; // +0x44
    glitch::video::SColor m_minStartColor; // +0x48
    glitch::video::SColor m_maxStartColor; // +0x4C
    unsigned int m_minLifeTime; // +0x50
    unsigned int m_maxLifeTime; // +0x54
    unsigned int m_unk_58; // +0x58
    unsigned int m_unk_5C; // +0x5C
    int m_maxAngleDegrees; // +0x60
};
}}
SIZE_IS(glitch::scene::CParticleCylinderEmitter, 0x6C);
AT(glitch::scene::CParticleCylinderEmitter, m_unk_4, 0x4);
AT(glitch::scene::CParticleCylinderEmitter, m_maxParticlesPerSecond, 0x44);
AT(glitch::scene::CParticleCylinderEmitter, m_maxAngleDegrees, 0x60);

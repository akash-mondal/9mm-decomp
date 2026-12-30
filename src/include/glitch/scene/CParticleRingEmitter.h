#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/video/SColor.h"
#include "glitch/core/vector3d.h"
#include "glitch/scene/IParticleRingEmitter.h"

namespace glitch { namespace scene {
// size 0x64
struct CParticleRingEmitter : glitch::scene::IParticleRingEmitter {
    HEADER_INLINE virtual ~CParticleRingEmitter(); // slot +0x08 0x346f2c
    virtual int emitt(unsigned int, unsigned int, glitch::scene::SParticle *&); // slot +0x10 0x3467de
    HEADER_INLINE virtual void setDirection(const glitch::core::vector3df &); // slot +0x14 0x346dae
    HEADER_INLINE virtual void setMinParticlesPerSecond(unsigned int); // slot +0x18 0x346cb6
    HEADER_INLINE virtual void setMaxParticlesPerSecond(unsigned int); // slot +0x1C 0x346cc4
    HEADER_INLINE virtual void setMinStartColor(const glitch::video::SColor &); // slot +0x20 0x346cd2
    HEADER_INLINE virtual void setMaxStartColor(const glitch::video::SColor &); // slot +0x24 0x346ce2
    HEADER_INLINE virtual const glitch::core::vector3df &getDirection() const; // slot +0x28 0x346d0e
    HEADER_INLINE virtual unsigned int getMinParticlesPerSecond() const; // slot +0x2C 0x346d1a
    HEADER_INLINE virtual unsigned int getMaxParticlesPerSecond() const; // slot +0x30 0x346d26
    HEADER_INLINE virtual const glitch::video::SColor &getMinStartColor() const; // slot +0x34 0x346d32
    HEADER_INLINE virtual const glitch::video::SColor &getMaxStartColor() const; // slot +0x38 0x346d3e
    HEADER_INLINE virtual void setCenter(const glitch::core::vector3df &); // slot +0x44 0x346d92
    HEADER_INLINE virtual void setRadius(float); // slot +0x48 0x346cf2
    HEADER_INLINE virtual void setRingThickness(float); // slot +0x4C 0x346d00
    HEADER_INLINE virtual const glitch::core::vector3df &getCenter() const; // slot +0x50 0x346d4a
    HEADER_INLINE virtual float getRadius() const; // slot +0x54 0x346d56
    HEADER_INLINE virtual float getRingThickness() const; // slot +0x58 0x346d62
    HEADER_INLINE virtual unsigned int getMinLifeTime() const; // slot +0x5C 0x346d6e
    HEADER_INLINE virtual unsigned int getMaxLifeTime() const; // slot +0x60 0x346d7a
    HEADER_INLINE virtual int getMaxAngleDegrees() const; // slot +0x64 0x346d86

    CParticleRingEmitter(const glitch::core::vector3df &, float, float, const glitch::core::vector3df &, unsigned int, unsigned int, const glitch::video::SColor &, const glitch::video::SColor &, unsigned int, unsigned int, int); // 0x3466e2

    std::vector<glitch::scene::SParticle, glitch::core::SAllocator<glitch::scene::SParticle> > m_unk_4; // +0x4
    glitch::core::vector3df m_center; // +0x10
    float m_radius; // +0x1C
    float m_ringThickness; // +0x20
    glitch::core::vector3df m_direction; // +0x24
    unsigned int m_minParticlesPerSecond; // +0x30
    unsigned int m_maxParticlesPerSecond; // +0x34
    glitch::video::SColor m_minStartColor; // +0x38
    glitch::video::SColor m_maxStartColor; // +0x3C
    unsigned int m_minLifeTime; // +0x40
    unsigned int m_maxLifeTime; // +0x44
    unsigned int m_unk_48; // +0x48
    unsigned int m_unk_4C; // +0x4C
    int m_maxAngleDegrees; // +0x50
    char pad_54[8]; // +0x54
};
}}
SIZE_IS(glitch::scene::CParticleRingEmitter, 0x64);
AT(glitch::scene::CParticleRingEmitter, m_unk_4, 0x4);
AT(glitch::scene::CParticleRingEmitter, m_minStartColor, 0x38);
AT(glitch::scene::CParticleRingEmitter, m_maxAngleDegrees, 0x50);

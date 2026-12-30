#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/core/vector3d.h"
#include "glitch/scene/IParticleEmitter.h"

namespace glitch { namespace scene {
// size 0x80
struct CParticlePointEmitter : glitch::scene::IParticleEmitter {
    virtual void serializeAttributes(glitch::io::IAttributes *, glitch::io::SAttributeReadWriteOptions *) const; // slot +0x00 0x345f56
    HEADER_INLINE virtual ~CParticlePointEmitter(); // slot +0x08 0x346654
    virtual int emitt(unsigned int, unsigned int, glitch::scene::SParticle *&); // slot +0x10 0x346218
    HEADER_INLINE virtual void setDirection(const glitch::core::vector3df &); // slot +0x14 0x3465b4
    HEADER_INLINE virtual void setMinParticlesPerSecond(unsigned int); // slot +0x18 0x346518
    HEADER_INLINE virtual void setMaxParticlesPerSecond(unsigned int); // slot +0x1C 0x346526
    HEADER_INLINE virtual void setMinStartColor(const glitch::video::SColor &); // slot +0x20 0x346534
    HEADER_INLINE virtual void setMaxStartColor(const glitch::video::SColor &); // slot +0x24 0x346544
    HEADER_INLINE virtual const glitch::core::vector3df &getDirection() const; // slot +0x28 0x346554
    HEADER_INLINE virtual unsigned int getMinParticlesPerSecond() const; // slot +0x2C 0x346560
    HEADER_INLINE virtual unsigned int getMaxParticlesPerSecond() const; // slot +0x30 0x34656c
    HEADER_INLINE virtual CGameObject **getMinStartColor() const; // slot +0x34 0x346578
    HEADER_INLINE virtual CGameObject **getMaxStartColor() const; // slot +0x38 0x346584
    virtual int deserializeAttributes(int, glitch::io::IAttributes *, glitch::io::SAttributeReadWriteOptions *); // slot +0x3C 0x34606c
    HEADER_INLINE virtual unsigned int getMinLifeTime() const; // slot +0x44 0x346590
    HEADER_INLINE virtual unsigned int getMaxLifeTime() const; // slot +0x48 0x34659c
    HEADER_INLINE virtual int getMaxAngleDegrees() const; // slot +0x4C 0x3465a8

    CParticlePointEmitter(const glitch::core::vector3df &, unsigned int, unsigned int, glitch::video::SColor, glitch::video::SColor, unsigned int, unsigned int, int); // 0x34645a

    int m_unk_4; // +0x4
    int m_unk_8; // +0x8
    int m_unk_C; // +0xC
    glitch::core::vector3df m_unk_10; // +0x10
    unsigned int m_unk_1C; // +0x1C
    int m_unk_20; // +0x20
    CGameObject *m_unk_24; // +0x24
    CGameObject *m_unk_28; // +0x28
    glitch::core::vector3df m_unk_2C; // +0x2C
    char pad_38[16]; // +0x38
    glitch::core::vector3df m_direction; // +0x48
    unsigned int m_minParticlesPerSecond; // +0x54
    unsigned int m_maxParticlesPerSecond; // +0x58
    CGameObject *m_minStartColor; // +0x5C
    CGameObject *m_maxStartColor; // +0x60
    unsigned int m_minLifeTime; // +0x64
    unsigned int m_maxLifeTime; // +0x68
    int m_maxAngleDegrees; // +0x6C
    int m_unk_70; // +0x70
    int m_unk_74; // +0x74
};
}}
SIZE_IS(glitch::scene::CParticlePointEmitter, 0x80);
AT(glitch::scene::CParticlePointEmitter, m_unk_4, 0x4);
AT(glitch::scene::CParticlePointEmitter, m_direction, 0x48);
AT(glitch::scene::CParticlePointEmitter, m_unk_74, 0x74);

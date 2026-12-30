#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/IFpsParticleRotationAffector.h"
#include "glitch/core/vector3d.h"

// size 0x50
struct CFpsParticleRotationAffector : IFpsParticleRotationAffector {
    HEADER_INLINE virtual ~CFpsParticleRotationAffector(); // slot +0x08 0x12303a
    virtual void affect(unsigned int, unsigned int, CParticleArray &, unsigned int); // slot +0x10 0x1228a2
    virtual void Serialize(CMemoryStream &); // slot +0x24 0x1227ce
    virtual int Deserialize(CMemoryStream &); // slot +0x28 0x122724
    HEADER_INLINE virtual void setPivotPoint(const glitch::core::vector3df &); // slot +0x2C 0x122e82
    HEADER_INLINE virtual void setMinSpeed(const glitch::core::vector3df &); // slot +0x30 0x122e66
    HEADER_INLINE virtual void setMaxSpeed(const glitch::core::vector3df &); // slot +0x34 0x122e9e
    HEADER_INLINE virtual void setStartTimePercent(float); // slot +0x38 0x122e0e
    HEADER_INLINE virtual void setEndTimePercent(float); // slot +0x3C 0x122e1c
    HEADER_INLINE virtual const glitch::core::vector3df &getPivotPoint() const; // slot +0x40 0x122e2a
    HEADER_INLINE virtual const glitch::core::vector3df &getMinSpeed() const; // slot +0x44 0x122e36
    HEADER_INLINE virtual const glitch::core::vector3df &getMaxSpeed() const; // slot +0x48 0x122e42
    HEADER_INLINE virtual float getStartTimePercent() const; // slot +0x4C 0x122e4e
    HEADER_INLINE virtual float getEndTimePercent() const; // slot +0x50 0x122e5a

    CFpsParticleRotationAffector(IFpsParticleSystemSceneNode *, const glitch::core::vector3df &, const glitch::core::vector3df &, const glitch::core::vector3df &, float, float); // 0x122d22

    IFpsParticleSystemSceneNode *m_fpsParticleSystemSceneNode; // +0x8
    int m_unk_C; // +0xC
    int m_unk_10; // +0x10
    int m_unk_14; // +0x14
    glitch::core::vector3df m_pivotPoint; // +0x18
    glitch::core::vector3df m_minSpeed; // +0x24
    glitch::core::vector3df m_maxSpeed; // +0x30
    float m_startTimePercent; // +0x3C
    float m_endTimePercent; // +0x40
    unsigned int m_unk_44; // +0x44
};
SIZE_IS(CFpsParticleRotationAffector, 0x50);
AT(CFpsParticleRotationAffector, m_fpsParticleSystemSceneNode, 0x8);
AT(CFpsParticleRotationAffector, m_minSpeed, 0x24);
AT(CFpsParticleRotationAffector, m_unk_44, 0x44);

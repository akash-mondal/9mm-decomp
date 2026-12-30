#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/IFpsParticleRotationAffector.h"
#include "glitch/core/vector3d.h"

// size 0x50
struct CFpsParticleRotationAffector : IFpsParticleRotationAffector {
    virtual void affect(unsigned int, unsigned int, CParticleArray &, unsigned int); // slot +0x10 0x1228a2
    virtual void Serialize(CMemoryStream &); // slot +0x24 0x1227ce
    virtual int Deserialize(CMemoryStream &); // slot +0x28 0x122724
    virtual void setPivotPoint(const glitch::core::vector3df &pivotPoint) { m_pivotPoint = pivotPoint; } // slot +0x2C 0x122e82
    virtual void setMinSpeed(const glitch::core::vector3df &minSpeed) { m_minSpeed = minSpeed; } // slot +0x30 0x122e66
    virtual void setMaxSpeed(const glitch::core::vector3df &maxSpeed) { m_maxSpeed = maxSpeed; } // slot +0x34 0x122e9e
    virtual void setStartTimePercent(float startTimePercent) { m_startTimePercent = startTimePercent; } // slot +0x38 0x122e0e
    virtual void setEndTimePercent(float endTimePercent) { m_endTimePercent = endTimePercent; } // slot +0x3C 0x122e1c
    virtual const glitch::core::vector3df &getPivotPoint() const { return m_pivotPoint; } // slot +0x40 0x122e2a
    virtual const glitch::core::vector3df &getMinSpeed() const { return m_minSpeed; } // slot +0x44 0x122e36
    virtual const glitch::core::vector3df &getMaxSpeed() const { return m_maxSpeed; } // slot +0x48 0x122e42
    virtual float getStartTimePercent() const { return m_startTimePercent; } // slot +0x4C 0x122e4e
    virtual float getEndTimePercent() const { return m_endTimePercent; } // slot +0x50 0x122e5a

    CFpsParticleRotationAffector(IFpsParticleSystemSceneNode *, const glitch::core::vector3df &, const glitch::core::vector3df &, const glitch::core::vector3df &, float, float); // 0x122d22

    IFpsParticleSystemSceneNode *m_fpsParticleSystemSceneNode; // +0x8
    glitch::core::vector3df m_unk_C; // +0xC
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

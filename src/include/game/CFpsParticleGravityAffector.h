#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/IFpsParticleGravityAffector.h"
#include "glitch/core/vector3d.h"

// size 0x24
struct CFpsParticleGravityAffector : IFpsParticleGravityAffector {
    virtual void affect(unsigned int, unsigned int, CParticleArray &, unsigned int); // slot +0x10 0x12229e
    virtual void Serialize(CMemoryStream &); // slot +0x24 0x122224
    virtual int Deserialize(CMemoryStream &); // slot +0x28 0x1221bc
    virtual void setStartTimePercent(float startTimePercent) { m_startTimePercent = startTimePercent; } // slot +0x2C 0x1224c8
    virtual void setEndTimePercent(float endTimePercent) { m_endTimePercent = endTimePercent; } // slot +0x30 0x1224d6
    virtual void setGravity(const glitch::core::vector3df &gravity) { m_gravity = gravity; } // slot +0x34 0x122508
    virtual float getStartTimePercent() const { return m_startTimePercent; } // slot +0x38 0x1224e4
    virtual float getEndTimePercent() const { return m_endTimePercent; } // slot +0x3C 0x1224f0
    virtual const glitch::core::vector3df &getGravity() const { return m_gravity; } // slot +0x40 0x1224fc

    CFpsParticleGravityAffector(const glitch::core::vector3df &, float, float); // 0x12211e

    glitch::core::vector3df m_gravity; // +0x8
    float m_startTimePercent; // +0x14
    float m_endTimePercent; // +0x18
};
SIZE_IS(CFpsParticleGravityAffector, 0x24);
AT(CFpsParticleGravityAffector, m_gravity, 0x8);
AT(CFpsParticleGravityAffector, m_endTimePercent, 0x18);

#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/IFpsParticleAttractionAffector.h"
#include "glitch/core/vector3d.h"

// size 0x28
struct CFpsParticleAttractionAffector : IFpsParticleAttractionAffector {
    virtual void affect(unsigned int, unsigned int, CParticleArray &, unsigned int); // slot +0x10 0x1203b6
    virtual void Serialize(CMemoryStream &); // slot +0x24 0x120326
    virtual int Deserialize(CMemoryStream &); // slot +0x28 0x1202ac
    virtual void setPoint(const glitch::core::vector3df &point) { m_point = point; } // slot +0x2C 0x120658
    virtual void setAttract(bool attract) { m_attract = attract; } // slot +0x30 0x1205d8
    virtual void setAffectX(bool affectX) { m_affectX = affectX; } // slot +0x34 0x1205e6
    virtual void setAffectY(bool affectY) { m_affectY = affectY; } // slot +0x38 0x1205f4
    virtual void setAffectZ(bool affectZ) { m_affectZ = affectZ; } // slot +0x3C 0x120602
    virtual const glitch::core::vector3df &getPoint() const { return m_point; } // slot +0x40 0x120610
    virtual bool getAttract() const { return m_attract; } // slot +0x44 0x120628
    virtual bool getAffectX() const { return m_affectX; } // slot +0x48 0x120634
    virtual bool getAffectY() const { return m_affectY; } // slot +0x4C 0x120640
    virtual bool getAffectZ() const { return m_affectZ; } // slot +0x50 0x12064c
    virtual void setSpeed(float speed) { m_speed = speed; } // slot +0x54 0x1205ca
    virtual float getSpeed() const { return m_speed; } // slot +0x58 0x12061c

    CFpsParticleAttractionAffector(const glitch::core::vector3df &, float, bool, bool, bool, bool); // 0x1204e2

    glitch::core::vector3df m_point; // +0x8
    float m_speed; // +0x14
    bool m_affectX; // +0x18
    bool m_affectY; // +0x19
    bool m_affectZ; // +0x1A
    bool m_attract; // +0x1B
    unsigned int m_unk_1C; // +0x1C
};
SIZE_IS(CFpsParticleAttractionAffector, 0x28);
AT(CFpsParticleAttractionAffector, m_point, 0x8);
AT(CFpsParticleAttractionAffector, m_affectY, 0x19);
AT(CFpsParticleAttractionAffector, m_unk_1C, 0x1C);

#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/IFpsParticleBoxEmitter.h"
#include "glitch/core/aabbox3d.h"
#include "glitch/core/vector3d.h"
#include "glitch/video/SColor.h"

// size 0x74
struct CFpsParticleBoxEmitter : IFpsParticleBoxEmitter {
    virtual ~CFpsParticleBoxEmitter(); // slot +0x08 0x12146a
    virtual unsigned int emitt(unsigned int, unsigned int, CParticleArray &, glitch::video::E_ORIENTATION); // slot +0x10 0x1209a2
    virtual void setDirection(const glitch::core::vector3df &direction) { m_direction = direction; } // slot +0x14 0x121944
    virtual void setMinParticlesPerSecond(unsigned int minParticlesPerSecond) { m_minParticlesPerSecond = minParticlesPerSecond; } // slot +0x18 0x12167e
    virtual void setMaxParticlesPerSecond(unsigned int maxParticlesPerSecond) { m_maxParticlesPerSecond = maxParticlesPerSecond; } // slot +0x1C 0x12168c
    virtual void setMinStartColor(const glitch::video::SColor &minStartColor) { m_minStartColor = minStartColor; } // slot +0x20 0x1216c4
    virtual void setMaxStartColor(const glitch::video::SColor &maxStartColor) { m_maxStartColor = maxStartColor; } // slot +0x24 0x1216d4
    virtual const glitch::core::vector3df &getDirection() const { return m_direction; } // slot +0x28 0x121712
    virtual unsigned int getMinParticlesPerSecond() const { return m_minParticlesPerSecond; } // slot +0x2C 0x12172a
    virtual unsigned int getMaxParticlesPerSecond() const { return m_maxParticlesPerSecond; } // slot +0x30 0x121736
    virtual const glitch::video::SColor &getMinStartColor() const { return m_minStartColor; } // slot +0x34 0x121766
    virtual const glitch::video::SColor &getMaxStartColor() const { return m_maxStartColor; } // slot +0x38 0x121772
    virtual void setMaxAngleDegreesXY(int maxAngleDegreesXY) { m_maxAngleDegreesXY = maxAngleDegreesXY; } // slot +0x3C 0x12179a
    virtual void setMaxAngleDegreesYZ(int maxAngleDegreesYZ) { m_maxAngleDegreesYZ = maxAngleDegreesYZ; } // slot +0x40 0x1217a8
    virtual void setMaxAngleDegreesXZ(int maxAngleDegreesXZ) { m_maxAngleDegreesXZ = maxAngleDegreesXZ; } // slot +0x44 0x1217b6
    virtual void setInitialRotMin(int initialRotMin) { m_initialRotMin = initialRotMin; } // slot +0x48 0x1217c4
    virtual void setInitialRotMax(int initialRotMax) { m_initialRotMax = initialRotMax; } // slot +0x4C 0x1217d2
    virtual int getMaxAngleDegreesXY() const { return m_maxAngleDegreesXY; } // slot +0x50 0x121804
    virtual int getMaxAngleDegreesYZ() const { return m_maxAngleDegreesYZ; } // slot +0x54 0x121810
    virtual int getMaxAngleDegreesXZ() const { return m_maxAngleDegreesXZ; } // slot +0x58 0x12181c
    virtual int getInitialRotMin() const { return m_initialRotMin; } // slot +0x5C 0x121828
    virtual int getInitialRotMax() const { return m_initialRotMax; } // slot +0x60 0x121834
    virtual glitch::core::vector3df getCenter() const { return m_box.getCenter(); } // slot +0x64 0x121850
    virtual void Reset() { m_unk_50 = 0; } // slot +0x70 0x121840
    virtual void Serialize(CMemoryStream &); // slot +0x74 0x12119a
    virtual void Deserialize(CMemoryStream &); // slot +0x78 0x120f40
    virtual void setBox(const glitch::core::aabbox3df &box) { m_box = box; } // slot +0x7C 0x1216e4
    virtual const glitch::core::aabbox3df &getBox() const { return m_box; } // slot +0x80 0x1217e0
    virtual void setSpeedVariation(unsigned int speedVariation) { m_speedVariation = speedVariation; } // slot +0x84 0x121670
    virtual void setParticleWidth(unsigned int particleWidth) { m_particleWidth = particleWidth; } // slot +0x88 0x12169a
    virtual void setParticleHeight(unsigned int particleHeight) { m_particleHeight = particleHeight; } // slot +0x8C 0x1216a8
    virtual void setSizeVariation(int sizeVariation) { m_sizeVariation = sizeVariation; } // slot +0x90 0x1216b6
    virtual unsigned int getSpeedVariation() const { return m_speedVariation; } // slot +0x94 0x12171e
    virtual unsigned int getParticleWidth() const { return m_particleWidth; } // slot +0x98 0x121742
    virtual unsigned int getParticleHeight() const { return m_particleHeight; } // slot +0x9C 0x12174e
    virtual int getSizeVariation() const { return m_sizeVariation; } // slot +0xA0 0x12175a
    virtual void setMinLifeTime(unsigned int minLifeTime) { m_minLifeTime = minLifeTime; } // slot +0xA4 0x12177e
    virtual void setMaxLifeTime(unsigned int maxLifeTime) { m_maxLifeTime = maxLifeTime; } // slot +0xA8 0x12178c
    virtual unsigned int getMinLifeTime() const { return m_minLifeTime; } // slot +0xAC 0x1217ec
    virtual unsigned int getMaxLifeTime() const { return m_maxLifeTime; } // slot +0xB0 0x1217f8

    CFpsParticleBoxEmitter(const glitch::core::aabbox3df &, const glitch::core::vector3df &, unsigned int, unsigned int, unsigned int, float, float, int, glitch::video::SColor, glitch::video::SColor, unsigned int, unsigned int, int, int, int, int, int); // 0x1214b2

    glitch::core::aabbox3df m_box; // +0x4
    glitch::core::vector3df m_direction; // +0x1C
    unsigned int m_speedVariation; // +0x28
    unsigned int m_minParticlesPerSecond; // +0x2C
    unsigned int m_maxParticlesPerSecond; // +0x30
    unsigned int m_particleWidth; // +0x34
    unsigned int m_particleHeight; // +0x38
    int m_sizeVariation; // +0x3C
    glitch::video::SColor m_minStartColor; // +0x40
    glitch::video::SColor m_maxStartColor; // +0x44
    unsigned int m_minLifeTime; // +0x48
    unsigned int m_maxLifeTime; // +0x4C
    unsigned int m_unk_50; // +0x50
    int m_unk_54; // +0x54
    int m_maxAngleDegreesXY; // +0x58
    int m_maxAngleDegreesYZ; // +0x5C
    int m_maxAngleDegreesXZ; // +0x60
    int m_initialRotMin; // +0x64
    int m_initialRotMax; // +0x68
};
SIZE_IS(CFpsParticleBoxEmitter, 0x74);
AT(CFpsParticleBoxEmitter, m_box, 0x4);
AT(CFpsParticleBoxEmitter, m_maxStartColor, 0x44);
AT(CFpsParticleBoxEmitter, m_initialRotMax, 0x68);

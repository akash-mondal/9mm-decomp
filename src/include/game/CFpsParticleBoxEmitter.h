#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/IFpsParticleBoxEmitter.h"
#include "glitch/core/aabbox3d.h"
#include "glitch/core/vector3d.h"

// size 0x74
struct CFpsParticleBoxEmitter : IFpsParticleBoxEmitter {
    virtual ~CFpsParticleBoxEmitter(); // slot +0x08 0x12146a
    virtual unsigned int emitt(unsigned int, unsigned int, CParticleArray &, glitch::video::E_ORIENTATION); // slot +0x10 0x1209a2
    virtual void setDirection(const glitch::core::vector3df &); // slot +0x14 0x121944
    virtual void setMinParticlesPerSecond(unsigned int); // slot +0x18 0x12167e
    virtual void setMaxParticlesPerSecond(unsigned int); // slot +0x1C 0x12168c
    virtual void setMinStartColor(const glitch::video::SColor &); // slot +0x20 0x1216c4
    virtual void setMaxStartColor(const glitch::video::SColor &); // slot +0x24 0x1216d4
    virtual const glitch::core::vector3df &getDirection() const; // slot +0x28 0x121712
    virtual unsigned int getMinParticlesPerSecond() const; // slot +0x2C 0x12172a
    virtual unsigned int getMaxParticlesPerSecond() const; // slot +0x30 0x121736
    virtual CGameObject **getMinStartColor() const; // slot +0x34 0x121766
    virtual CGameObject **getMaxStartColor() const; // slot +0x38 0x121772
    virtual void setMaxAngleDegreesXY(int); // slot +0x3C 0x12179a
    virtual void setMaxAngleDegreesYZ(int); // slot +0x40 0x1217a8
    virtual void setMaxAngleDegreesXZ(int); // slot +0x44 0x1217b6
    virtual void setInitialRotMin(int); // slot +0x48 0x1217c4
    virtual void setInitialRotMax(int); // slot +0x4C 0x1217d2
    virtual int getMaxAngleDegreesXY() const; // slot +0x50 0x121804
    virtual int getMaxAngleDegreesYZ() const; // slot +0x54 0x121810
    virtual int getMaxAngleDegreesXZ() const; // slot +0x58 0x12181c
    virtual int getInitialRotMin() const; // slot +0x5C 0x121828
    virtual int getInitialRotMax() const; // slot +0x60 0x121834
    virtual glitch::core::vector3df getCenter() const; // slot +0x64 0x121850
    virtual void Reset(); // slot +0x70 0x121840
    virtual void Serialize(CMemoryStream &); // slot +0x74 0x12119a
    virtual void Deserialize(CMemoryStream &); // slot +0x78 0x120f40
    virtual void setBox(const glitch::core::aabbox3df &); // slot +0x7C 0x1216e4
    virtual const glitch::core::aabbox3df &getBox() const; // slot +0x80 0x1217e0
    virtual void setSpeedVariation(unsigned int); // slot +0x84 0x121670
    virtual void setParticleWidth(unsigned int); // slot +0x88 0x12169a
    virtual void setParticleHeight(unsigned int); // slot +0x8C 0x1216a8
    virtual void setSizeVariation(int); // slot +0x90 0x1216b6
    virtual unsigned int getSpeedVariation() const; // slot +0x94 0x12171e
    virtual unsigned int getParticleWidth() const; // slot +0x98 0x121742
    virtual unsigned int getParticleHeight() const; // slot +0x9C 0x12174e
    virtual int getSizeVariation() const; // slot +0xA0 0x12175a
    virtual void setMinLifeTime(unsigned int); // slot +0xA4 0x12177e
    virtual void setMaxLifeTime(unsigned int); // slot +0xA8 0x12178c
    virtual unsigned int getMinLifeTime() const; // slot +0xAC 0x1217ec
    virtual unsigned int getMaxLifeTime() const; // slot +0xB0 0x1217f8

    CFpsParticleBoxEmitter(const glitch::core::aabbox3df &, const glitch::core::vector3df &, unsigned int, unsigned int, unsigned int, float, float, int, glitch::video::SColor, glitch::video::SColor, unsigned int, unsigned int, int, int, int, int, int); // 0x1214b2

    glitch::core::aabbox3df m_box; // +0x4
    glitch::core::vector3df m_direction; // +0x1C
    unsigned int m_speedVariation; // +0x28
    unsigned int m_minParticlesPerSecond; // +0x2C
    unsigned int m_maxParticlesPerSecond; // +0x30
    unsigned int m_particleWidth; // +0x34
    unsigned int m_particleHeight; // +0x38
    int m_sizeVariation; // +0x3C
    bool m_minStartColor; // +0x40
    bool m_unk_41; // +0x41
    bool m_unk_42; // +0x42
    bool m_unk_43; // +0x43
    CGameObject *m_maxStartColor; // +0x44
    unsigned int m_minLifeTime; // +0x48
    unsigned int m_maxLifeTime; // +0x4C
    int m_unk_50; // +0x50
    int m_unk_54; // +0x54
    int m_maxAngleDegreesXY; // +0x58
    int m_maxAngleDegreesYZ; // +0x5C
    int m_maxAngleDegreesXZ; // +0x60
    int m_initialRotMin; // +0x64
    int m_initialRotMax; // +0x68
};
SIZE_IS(CFpsParticleBoxEmitter, 0x74);
AT(CFpsParticleBoxEmitter, m_box, 0x4);
AT(CFpsParticleBoxEmitter, m_unk_43, 0x43);
AT(CFpsParticleBoxEmitter, m_initialRotMax, 0x68);

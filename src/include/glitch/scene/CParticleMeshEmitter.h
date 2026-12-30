#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/core/vector3d.h"
#include "glitch/scene/IParticleMeshEmitter.h"

namespace glitch { namespace scene {
// size 0x6C
struct CParticleMeshEmitter : glitch::scene::IParticleMeshEmitter {
    virtual ~CParticleMeshEmitter(); // slot +0x08 0x345eb6
    virtual bool emitt(unsigned int, unsigned int, glitch::scene::SParticle *&); // slot +0x10 0x3458fa
    virtual void setDirection(const glitch::core::vector3df &); // slot +0x14 0x345d1e
    virtual void setMinParticlesPerSecond(unsigned int); // slot +0x18 0x345c3a
    virtual void setMaxParticlesPerSecond(unsigned int); // slot +0x1C 0x345c48
    virtual void setMinStartColor(const glitch::video::SColor &); // slot +0x20 0x345c56
    virtual void setMaxStartColor(const glitch::video::SColor &); // slot +0x24 0x345c66
    virtual const glitch::core::vector3df &getDirection() const; // slot +0x28 0x345c8e
    virtual unsigned int getMinParticlesPerSecond() const; // slot +0x2C 0x345cb2
    virtual unsigned int getMaxParticlesPerSecond() const; // slot +0x30 0x345cbe
    virtual CGameObject **getMinStartColor() const; // slot +0x34 0x345cca
    virtual CGameObject **getMaxStartColor() const; // slot +0x38 0x345cd6
    virtual void setMesh(const boost::intrusive_ptr<const glitch::scene::IMesh> &); // slot +0x44 0x345902
    virtual void setUseNormalDirection(bool); // slot +0x48 0x345c10
    virtual void setNormalDirectionModifier(float); // slot +0x4C 0x345c1e
    virtual void setEveryMeshVertex(bool); // slot +0x50 0x345c2c
    virtual const glitch::scene::IMesh **getMesh() const; // slot +0x54 0x345c76
    virtual bool isUsingNormalDirection() const; // slot +0x58 0x345c82
    virtual float getNormalDirectionModifier() const; // slot +0x5C 0x345c9a
    virtual bool getEveryMeshVertex() const; // slot +0x60 0x345ca6
    virtual bool getUseNormalDirection() const; // slot +0x64 0x345ce2
    virtual int getMBNumber() const; // slot +0x68 0x345cee
    virtual unsigned int getMinLifeTime() const; // slot +0x6C 0x345cfa
    virtual unsigned int getMaxLifeTime() const; // slot +0x70 0x345d06
    virtual int getMaxAngleDegrees() const; // slot +0x74 0x345d12

    CParticleMeshEmitter(const boost::intrusive_ptr<const glitch::scene::IMesh> &, bool, const glitch::core::vector3df &, float, int, bool, unsigned int, unsigned int, const glitch::video::SColor &, const glitch::video::SColor &, unsigned int, unsigned int, int); // 0x345a0c

    boost::intrusive_ptr<const glitch::scene::IMesh> m_mesh; // +0x4
    int m_unk_8; // +0x8
    unsigned int m_unk_C; // +0xC
    int m_mbNumber; // +0x10
    std::vector<int, glitch::core::SAllocator<int> > m_unk_14; // +0x14
    bool m_everyMeshVertex; // +0x20
    bool m_useNormalDirection; // +0x21
    float m_normalDirectionModifier; // +0x24
    std::vector<glitch::scene::SParticle, glitch::core::SAllocator<glitch::scene::SParticle> > m_unk_28; // +0x28
    glitch::core::vector3df m_direction; // +0x34
    unsigned int m_minParticlesPerSecond; // +0x40
    unsigned int m_maxParticlesPerSecond; // +0x44
    CGameObject *m_minStartColor; // +0x48
    CGameObject *m_maxStartColor; // +0x4C
    unsigned int m_minLifeTime; // +0x50
    unsigned int m_maxLifeTime; // +0x54
    int m_unk_58; // +0x58
    int m_unk_5C; // +0x5C
    int m_maxAngleDegrees; // +0x60
};
}}
SIZE_IS(glitch::scene::CParticleMeshEmitter, 0x6C);
AT(glitch::scene::CParticleMeshEmitter, m_mesh, 0x4);
AT(glitch::scene::CParticleMeshEmitter, m_direction, 0x34);
AT(glitch::scene::CParticleMeshEmitter, m_maxAngleDegrees, 0x60);

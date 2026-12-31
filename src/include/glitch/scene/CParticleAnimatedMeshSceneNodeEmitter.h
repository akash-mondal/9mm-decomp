#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/video/SColor.h"
#include "glitch/core/vector3d.h"
#include "glitch/scene/IAnimatedMesh.h"
#include "glitch/scene/IParticleAnimatedMeshSceneNodeEmitter.h"

namespace glitch { namespace scene {
// size 0x74
struct CParticleAnimatedMeshSceneNodeEmitter : glitch::scene::IParticleAnimatedMeshSceneNodeEmitter {
    HEADER_INLINE virtual ~CParticleAnimatedMeshSceneNodeEmitter() HEADER_EMPTY_BODY // slot +0x08 0x343338
    virtual int emitt(unsigned int, unsigned int, glitch::scene::SParticle *&); // slot +0x10 0x342c72
    HEADER_INLINE virtual void setDirection(const glitch::core::vector3df &); // slot +0x14 0x3431c0
    HEADER_INLINE virtual void setMinParticlesPerSecond(unsigned int); // slot +0x18 0x3430dc
    HEADER_INLINE virtual void setMaxParticlesPerSecond(unsigned int); // slot +0x1C 0x3430ea
    HEADER_INLINE virtual void setMinStartColor(const glitch::video::SColor &); // slot +0x20 0x3430f8
    HEADER_INLINE virtual void setMaxStartColor(const glitch::video::SColor &); // slot +0x24 0x343108
    HEADER_INLINE virtual const glitch::core::vector3df &getDirection() const; // slot +0x28 0x343130
    HEADER_INLINE virtual unsigned int getMinParticlesPerSecond() const; // slot +0x2C 0x343154
    HEADER_INLINE virtual unsigned int getMaxParticlesPerSecond() const; // slot +0x30 0x343160
    HEADER_INLINE virtual const glitch::video::SColor &getMinStartColor() const; // slot +0x34 0x34316c
    HEADER_INLINE virtual const glitch::video::SColor &getMaxStartColor() const; // slot +0x38 0x343178
    virtual void setAnimatedMeshSceneNode(glitch::scene::IAnimatedMeshSceneNode *); // slot +0x44 0x342c7a
    HEADER_INLINE virtual void setUseNormalDirection(bool); // slot +0x48 0x3430b2
    HEADER_INLINE virtual void setNormalDirectionModifier(float); // slot +0x4C 0x3430c0
    HEADER_INLINE virtual void setEveryMeshVertex(bool); // slot +0x50 0x3430ce
    HEADER_INLINE virtual glitch::scene::IAnimatedMeshSceneNode *getAnimatedMeshSceneNode() const; // slot +0x54 0x343118
    HEADER_INLINE virtual bool isUsingNormalDirection() const; // slot +0x58 0x343124
    HEADER_INLINE virtual float getNormalDirectionModifier() const; // slot +0x5C 0x34313c
    HEADER_INLINE virtual bool getEveryMeshVertex() const; // slot +0x60 0x343148
    HEADER_INLINE virtual bool getUseNormalDirection() const; // slot +0x64 0x343184
    HEADER_INLINE virtual int getMBNumber() const; // slot +0x68 0x343190
    HEADER_INLINE virtual unsigned int getMinLifeTime() const; // slot +0x6C 0x34319c
    HEADER_INLINE virtual unsigned int getMaxLifeTime() const; // slot +0x70 0x3431a8
    HEADER_INLINE virtual int getMaxAngleDegrees() const; // slot +0x74 0x3431b4

    CParticleAnimatedMeshSceneNodeEmitter(glitch::scene::IAnimatedMeshSceneNode *, bool, const glitch::core::vector3df &, float, int, bool, unsigned int, unsigned int, const glitch::video::SColor &, const glitch::video::SColor &, unsigned int, unsigned int, int); // 0x342e12

    glitch::scene::IAnimatedMeshSceneNode *m_animatedMeshSceneNode; // +0x4
    boost::intrusive_ptr<glitch::scene::IAnimatedMesh> m_referenceCounted; // +0x8
    boost::intrusive_ptr<const glitch::scene::IMesh> m_unk_C; // +0xC
    unsigned int m_unk_10; // +0x10
    unsigned int m_unk_14; // +0x14
    int m_mbNumber; // +0x18
    std::vector<int, glitch::core::SAllocator<int> > m_unk_1C; // +0x1C
    bool m_everyMeshVertex; // +0x28
    bool m_useNormalDirection; // +0x29
    float m_normalDirectionModifier; // +0x2C
    std::vector<glitch::scene::SParticle, glitch::core::SAllocator<glitch::scene::SParticle> > m_unk_30; // +0x30
    glitch::core::vector3df m_direction; // +0x3C
    unsigned int m_minParticlesPerSecond; // +0x48
    unsigned int m_maxParticlesPerSecond; // +0x4C
    glitch::video::SColor m_minStartColor; // +0x50
    glitch::video::SColor m_maxStartColor; // +0x54
    unsigned int m_minLifeTime; // +0x58
    unsigned int m_maxLifeTime; // +0x5C
    unsigned int m_unk_60; // +0x60
    unsigned int m_unk_64; // +0x64
    int m_maxAngleDegrees; // +0x68
};
}}
SIZE_IS(glitch::scene::CParticleAnimatedMeshSceneNodeEmitter, 0x74);
AT(glitch::scene::CParticleAnimatedMeshSceneNodeEmitter, m_animatedMeshSceneNode, 0x4);
AT(glitch::scene::CParticleAnimatedMeshSceneNodeEmitter, m_unk_30, 0x30);
AT(glitch::scene::CParticleAnimatedMeshSceneNodeEmitter, m_maxAngleDegrees, 0x68);

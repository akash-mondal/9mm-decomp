#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/video/SColor.h"
#include "glitch/scene/ISceneNode.h"

namespace glitch { namespace scene {
// size about 0x120 (never allocated alone)
struct IParticleSystemSceneNode : glitch::scene::ISceneNode {
    HEADER_INLINE virtual ~IParticleSystemSceneNode(); // slot +0x08 0x34b822
    virtual void setParticleSize(const glitch::core::dimension2df & = core::dimension2d<float>(5.0f, 5.0f)) = 0; // slot +0xF4
    virtual void setParticlesAreGlobal(bool = true) = 0; // slot +0xF8
    virtual glitch::scene::IParticleEmitter *getEmitter() = 0; // slot +0xFC
    virtual void setEmitter(glitch::scene::IParticleEmitter *) = 0; // slot +0x100
    virtual void addAffector(glitch::scene::IParticleAffector *) = 0; // slot +0x104
    virtual void removeAllAffectors() = 0; // slot +0x108
    virtual glitch::scene::CParticleAnimatedMeshSceneNodeEmitter *createAnimatedMeshSceneNodeEmitter(glitch::scene::IAnimatedMeshSceneNode *, bool, const glitch::core::vector3df &, float, int, bool, unsigned int, unsigned int, const glitch::video::SColor &, const glitch::video::SColor &, unsigned int, unsigned int, int) = 0; // slot +0x10C
    virtual glitch::scene::CParticleBoxEmitter *createBoxEmitter(const glitch::core::aabbox3df &, const glitch::core::vector3df &, unsigned int, unsigned int, const glitch::video::SColor &, const glitch::video::SColor &, unsigned int, unsigned int, int) = 0; // slot +0x110
    virtual glitch::scene::CParticleCylinderEmitter *createCylinderEmitter(const glitch::core::vector3df &, float, const glitch::core::vector3df &, float, bool, const glitch::core::vector3df &, unsigned int, unsigned int, const glitch::video::SColor &, const glitch::video::SColor &, unsigned int, unsigned int, int) = 0; // slot +0x114
    virtual glitch::scene::CParticleMeshEmitter *createMeshEmitter(const boost::intrusive_ptr<const glitch::scene::IMesh> &, bool, const glitch::core::vector3df &, float, int, bool, unsigned int, unsigned int, const glitch::video::SColor &, const glitch::video::SColor &, unsigned int, unsigned int, int) = 0; // slot +0x118
    virtual glitch::scene::CParticlePointEmitter *createPointEmitter(const glitch::core::vector3df &, unsigned int, unsigned int, const glitch::video::SColor &, const glitch::video::SColor &, unsigned int, unsigned int, int) = 0; // slot +0x11C
    virtual glitch::scene::CParticleRingEmitter *createRingEmitter(const glitch::core::vector3df &, float, float, const glitch::core::vector3df &, unsigned int, unsigned int, const glitch::video::SColor &, const glitch::video::SColor &, unsigned int, unsigned int, int) = 0; // slot +0x120
    virtual glitch::scene::CParticleSphereEmitter *createSphereEmitter(const glitch::core::vector3df &, float, const glitch::core::vector3df &, unsigned int, unsigned int, const glitch::video::SColor &, const glitch::video::SColor &, unsigned int, unsigned int, int) = 0; // slot +0x124
    virtual glitch::scene::CParticleAttractionAffector *createAttractionAffector(const glitch::core::vector3df &, float = 1.0f, bool = true, bool = true, bool = true, bool = true) = 0; // slot +0x128
    virtual glitch::scene::CParticleFadeOutAffector *createFadeOutParticleAffector(const glitch::video::SColor & = video::SColor(0,0,0,0), unsigned int = 1000) = 0; // slot +0x12C
    virtual glitch::scene::CParticleGravityAffector *createGravityAffector(const glitch::core::vector3df & = core::vector3df(0.0f,-0.03f,0.0f), unsigned int = 1000) = 0; // slot +0x130
    virtual glitch::scene::CParticleRotationAffector *createRotationAffector(const glitch::core::vector3df & = core::vector3df(5.0f,5.0f,5.0f), const glitch::core::vector3df & = core::vector3df(0.0f,0.0f,0.0f)) = 0; // slot +0x134
    virtual glitch::scene::CParticleSizeAffector *createSizeAffector(float, float, unsigned int, unsigned int) = 0; // slot +0x138
    virtual glitch::scene::CParticleSpinAffector *createSpinAffector(unsigned int, float) = 0; // slot +0x13C
    virtual int getNumberOfParticles() const = 0; // slot +0x140
    virtual void setBillboardType(glitch::scene::E_PARTICLE_BILLBOARD_TYPE) = 0; // slot +0x144
    virtual void setTransparency(float) = 0; // slot +0x148

    HEADER_INLINE IParticleSystemSceneNode(int, const glitch::core::vector3df &, const glitch::core::vector3df &, const glitch::core::vector3df &); // 0x34aebe
};
}}
SIZE_IS(glitch::scene::IParticleSystemSceneNode, 0x120); // estimated

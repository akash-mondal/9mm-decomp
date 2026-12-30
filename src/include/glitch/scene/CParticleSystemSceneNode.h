#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/video/SColor.h"
#include "glitch/core/aabbox3d.h"
#include "glitch/core/dimension2d.h"
#include "glitch/scene/IParticleSystemSceneNode.h"

namespace glitch { namespace scene {
// size 0x178
struct CParticleSystemSceneNode : glitch::scene::IParticleSystemSceneNode {
    virtual void serializeAttributes(glitch::io::IAttributes *, glitch::io::SAttributeReadWriteOptions * = 0) const; // slot +0x00 0x349a0a
    virtual void deserializeAttributes(glitch::io::IAttributes *, glitch::io::SAttributeReadWriteOptions * = 0); // slot +0x04 0x3495fe
    virtual ~CParticleSystemSceneNode(); // slot +0x08 0x34ad5c
    virtual bool onRegisterSceneNode(); // slot +0x10 0x349bc0
    virtual void onAnimate(unsigned int); // slot +0x14 0x34a222
    virtual void render(void *); // slot +0x1C 0x348f54
    virtual const glitch::core::aabbox3df &getBoundingBox() const; // slot +0x30 0x348f5a
    virtual unsigned int getMaterialCount() const; // slot +0x88 0x348f38
    HEADER_INLINE virtual glitch::scene::E_SCENE_NODE_TYPE getType() const; // slot +0xBC 0x34ae1a
    virtual glitch::scene::ISceneNode *clone(); // slot +0xC0 0x34a260
    virtual void setParticleSize(const glitch::core::dimension2df & = core::dimension2d<float>(5.0f, 5.0f)); // slot +0xF4 0x348f7a
    virtual void setParticlesAreGlobal(bool = true); // slot +0xF8 0x348f68
    virtual glitch::scene::IParticleEmitter *getEmitter(); // slot +0xFC 0x348ed8
    virtual void setEmitter(glitch::scene::IParticleEmitter *); // slot +0x100 0x348ee6
    virtual void addAffector(glitch::scene::IParticleAffector *); // slot +0x104 0x349b90
    virtual void removeAllAffectors(); // slot +0x108 0x34948e
    virtual glitch::scene::CParticleAnimatedMeshSceneNodeEmitter *createAnimatedMeshSceneNodeEmitter(glitch::scene::IAnimatedMeshSceneNode *, bool, const glitch::core::vector3df &, float, int, bool, unsigned int, unsigned int, const glitch::video::SColor &, const glitch::video::SColor &, unsigned int, unsigned int, int); // slot +0x10C 0x3493f6
    virtual glitch::scene::CParticleBoxEmitter *createBoxEmitter(const glitch::core::aabbox3df &, const glitch::core::vector3df &, unsigned int, unsigned int, const glitch::video::SColor &, const glitch::video::SColor &, unsigned int, unsigned int, int); // slot +0x110 0x34938e
    virtual glitch::scene::CParticleCylinderEmitter *createCylinderEmitter(const glitch::core::vector3df &, float, const glitch::core::vector3df &, float, bool, const glitch::core::vector3df &, unsigned int, unsigned int, const glitch::video::SColor &, const glitch::video::SColor &, unsigned int, unsigned int, int); // slot +0x114 0x349308
    virtual glitch::scene::CParticleMeshEmitter *createMeshEmitter(const boost::intrusive_ptr<const glitch::scene::IMesh> &, bool, const glitch::core::vector3df &, float, int, bool, unsigned int, unsigned int, const glitch::video::SColor &, const glitch::video::SColor &, unsigned int, unsigned int, int); // slot +0x118 0x349270
    virtual glitch::scene::CParticlePointEmitter *createPointEmitter(const glitch::core::vector3df &, unsigned int, unsigned int, const glitch::video::SColor &, const glitch::video::SColor &, unsigned int, unsigned int, int); // slot +0x11C 0x34920e
    virtual glitch::scene::CParticleRingEmitter *createRingEmitter(const glitch::core::vector3df &, float, float, const glitch::core::vector3df &, unsigned int, unsigned int, const glitch::video::SColor &, const glitch::video::SColor &, unsigned int, unsigned int, int); // slot +0x120 0x34919c
    virtual glitch::scene::CParticleSphereEmitter *createSphereEmitter(const glitch::core::vector3df &, float, const glitch::core::vector3df &, unsigned int, unsigned int, const glitch::video::SColor &, const glitch::video::SColor &, unsigned int, unsigned int, int); // slot +0x124 0x349130
    virtual glitch::scene::CParticleAttractionAffector *createAttractionAffector(const glitch::core::vector3df &, float = 1.0f, bool = true, bool = true, bool = true, bool = true); // slot +0x128 0x3490ba
    virtual glitch::scene::CParticleFadeOutAffector *createFadeOutParticleAffector(const glitch::video::SColor & = video::SColor(0,0,0,0), unsigned int = 1000); // slot +0x12C 0x349086
    virtual glitch::scene::CParticleGravityAffector *createGravityAffector(const glitch::core::vector3df & = core::vector3df(0.0f,-0.03f,0.0f), unsigned int = 1000); // slot +0x130 0x349052
    virtual glitch::scene::CParticleRotationAffector *createRotationAffector(const glitch::core::vector3df & = core::vector3df(5.0f,5.0f,5.0f), const glitch::core::vector3df & = core::vector3df(0.0f,0.0f,0.0f)); // slot +0x134 0x34901e
    virtual glitch::scene::CParticleSizeAffector *createSizeAffector(float, float, unsigned int, unsigned int); // slot +0x138 0x348fdc
    virtual glitch::scene::CParticleSpinAffector *createSpinAffector(unsigned int, float); // slot +0x13C 0x348fa8
    HEADER_INLINE virtual int getNumberOfParticles() const; // slot +0x140 0x34ae24
    virtual void setBillboardType(glitch::scene::E_PARTICLE_BILLBOARD_TYPE); // slot +0x144 0x348f96
    virtual void setTransparency(float); // slot +0x148 0x348f42
    virtual boost::intrusive_ptr<glitch::video::CMaterial> *getMaterial(unsigned int); // slot +0x14C 0x348f2a

    CParticleSystemSceneNode(bool, int, const glitch::core::vector3df &, const glitch::core::vector3df &, const glitch::core::vector3df &); // 0x3494d4
    void doParticleSystem(unsigned int); // 0x349c2a
    IParticleAffector * createScaleParticleAffector(const core::dimension2df & scaleTo); // only inlined in the original

    std::list<glitch::scene::IParticleAffector *, glitch::core::SAllocator<glitch::scene::IParticleAffector *> > m_unk_118; // +0x118
    glitch::scene::IParticleEmitter *m_emitter; // +0x120
    std::vector<glitch::scene::SParticle, glitch::core::SAllocator<glitch::scene::SParticle> > m_unk_124; // +0x124
    glitch::core::dimension2df m_particleWidth; // +0x130
    unsigned int m_unk_138; // +0x138
    int m_unk_13C; // +0x13C
    glitch::core::aabbox3df m_boundingBox; // +0x140
    boost::intrusive_ptr<glitch::scene::CMeshBuffer> m_referenceCounted; // +0x158
    boost::intrusive_ptr<glitch::video::CMaterial> m_unk_15C; // +0x15C
    int m_unk_160; // +0x160
    glitch::scene::E_PARTICLE_BILLBOARD_TYPE m_billboardType; // +0x164
    bool m_particlesAreGlobal; // +0x168
    float m_transparency; // +0x16C
};
}}
SIZE_IS(glitch::scene::CParticleSystemSceneNode, 0x178);
AT(glitch::scene::CParticleSystemSceneNode, m_unk_118, 0x118);
AT(glitch::scene::CParticleSystemSceneNode, m_boundingBox, 0x140);
AT(glitch::scene::CParticleSystemSceneNode, m_transparency, 0x16C);

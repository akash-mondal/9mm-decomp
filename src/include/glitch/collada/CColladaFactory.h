#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/collada/SBufferConfig.h"

namespace glitch { namespace collada {
// size about 0x4 (never allocated alone)
struct CColladaFactory {
    virtual ~CColladaFactory(); // slot +0x00 0x2d1b30
    virtual glitch::collada::CSceneNodeAnimator *createAnimator(const glitch::collada::CColladaDatabase &, glitch::collada::SLibraryAnimationClips *); // slot +0x08 0x2d1ef6
    virtual glitch::collada::CLightSceneNode *createLight(const glitch::collada::CColladaDatabase &, glitch::collada::SLight *); // slot +0x0C 0x2d1ec2
    virtual void getAdditionalEffects(const glitch::collada::CColladaDatabase &, glitch::collada::SEffect *, glitch::collada::SEffectList &); // slot +0x10 0x2d1a6c
    virtual glitch::core::stringc getEffectName(const glitch::collada::CColladaDatabase &, const char *, const char *); // slot +0x14 0x2d1e98
    HEADER_INLINE virtual bool createMaterialRenderer(const glitch::collada::CColladaDatabase &, glitch::video::IVideoDriver *, glitch::collada::SEffect *, glitch::collada::CRootSceneNode *); // slot +0x18 0x2b174
    virtual boost::intrusive_ptr<glitch::video::CMaterialRenderer> createMaterialRenderer(const glitch::collada::CColladaDatabase &, glitch::video::IVideoDriver *, glitch::collada::SEffect *, const char *, const char *, glitch::collada::CRootSceneNode *); // slot +0x1C 0x2d2bbc
    virtual boost::intrusive_ptr<glitch::video::CMaterial> createMaterial(const glitch::collada::CColladaDatabase &, glitch::video::IVideoDriver *, glitch::collada::SMaterial *, glitch::collada::CRootSceneNode *); // slot +0x20 0x2d3336
    virtual boost::intrusive_ptr<glitch::video::CMaterialVertexAttributeMap> createMaterialVertexAttributeMap(const glitch::collada::CColladaDatabase &, glitch::collada::SInstanceMaterial *, const boost::intrusive_ptr<glitch::collada::IMesh> &, const boost::intrusive_ptr<glitch::video::CMaterial> &, unsigned int, bool); // slot +0x24 0x2d2244
    virtual glitch::collada::SBufferConfig getVertexBufferConfig(const glitch::collada::CColladaDatabase &, glitch::collada::SGeometry *); // slot +0x28 0x2d1a72
    virtual glitch::collada::SBufferConfig getIndexBufferConfig(const glitch::collada::CColladaDatabase &, glitch::collada::SGeometry *); // slot +0x2C 0x2d2232
    virtual bool isSharingMeshBuffers(const glitch::collada::CColladaDatabase &, glitch::collada::SGeometry *); // slot +0x30 0x2d1a84
    virtual boost::intrusive_ptr<glitch::collada::CMesh> createGeometry(const glitch::collada::CColladaDatabase &, glitch::video::IVideoDriver *, glitch::collada::SGeometry *); // slot +0x34 0x2d1df2
    virtual boost::intrusive_ptr<glitch::collada::CMorphingMesh> createMorph(const glitch::collada::CColladaDatabase &, glitch::video::IVideoDriver *, glitch::collada::SController *, glitch::collada::CRootSceneNode *); // slot +0x38 0x2d1d9c
    virtual glitch::collada::CSceneNode *createNode(const glitch::collada::CColladaDatabase &, glitch::collada::SNode *); // slot +0x3C 0x2d1d34
    virtual glitch::collada::CBillboardSceneNode *createBillboard(const glitch::collada::CColladaDatabase &, glitch::collada::SNode *); // slot +0x40 0x2d1d68
    virtual glitch::collada::CCameraSceneNode *createCameraNode(const glitch::collada::CColladaDatabase &, glitch::collada::SCamera *); // slot +0x44 0x2d1d00
    virtual glitch::collada::CMeshSceneNode *createMeshNode(const glitch::collada::CColladaDatabase &, const boost::intrusive_ptr<glitch::collada::IMesh> &, void *); // slot +0x48 0x2d1f2a
    virtual glitch::collada::CSkinnedMeshSceneNode *createSkinNode(const glitch::collada::CColladaDatabase &, const boost::intrusive_ptr<glitch::collada::IMesh> &, void *); // slot +0x4C 0x2d21bc
    virtual glitch::collada::CModularSkinnedMeshSceneNode *createModularSkinNode(const glitch::collada::CColladaDatabase &, const boost::intrusive_ptr<glitch::collada::IMesh> &, void *); // slot +0x50 0x2d2146
    virtual glitch::collada::CRootSceneNode *createScene(const glitch::collada::CColladaDatabase &); // slot +0x54 0x2d1cd4
    virtual boost::intrusive_ptr<glitch::collada::CSkinnedMesh> createSkin(const glitch::collada::CColladaDatabase &, glitch::video::IVideoDriver *, glitch::collada::SController *, glitch::collada::CRootSceneNode *); // slot +0x58 0x2d1c7e
    virtual boost::intrusive_ptr<glitch::collada::CModularSkinnedMesh> createModularSkin(const glitch::collada::CColladaDatabase &, glitch::collada::SInstanceModularSkin *, glitch::collada::CRootSceneNode *); // slot +0x5C 0x2d1c1c
    virtual glitch::collada::CCoronasSceneNode *createCoronas(const glitch::collada::CColladaDatabase &, glitch::video::IVideoDriver *, glitch::collada::SCoronas *, glitch::collada::CRootSceneNode *); // slot +0x60 0x2d1bda
    virtual glitch::collada::CGlitchNewParticleSystemSceneNode *createGlitchNewParticleSystem(const glitch::collada::CColladaDatabase &, glitch::video::IVideoDriver *, glitch::collada::SGNPSEmitter *, glitch::res::vector<glitch::res::String> *, glitch::collada::CRootSceneNode *); // slot +0x64 0x2d1fa0
    virtual glitch::collada::CParticleSystemSceneNode *createParticleSystem(const glitch::collada::CColladaDatabase &, glitch::video::IVideoDriver *, glitch::collada::SEmitter *, glitch::res::vector<glitch::res::String> *, glitch::collada::CRootSceneNode *); // slot +0x68 0x2d342e
    virtual glitch::collada::particle_system::CGravityForceSceneNode *createParticleSystemGravityForce(const glitch::collada::CColladaDatabase &, glitch::collada::SForce *); // slot +0x6C 0x2d1b72
    virtual glitch::collada::particle_system::CWindForceSceneNode *createParticleSystemWindForce(const glitch::collada::CColladaDatabase &, glitch::collada::SForce *); // slot +0x70 0x2d1b3e
    virtual glitch::collada::particle_system::CDeflectorForceSceneNode *createParticleSystemDeflectorForce(const glitch::collada::CColladaDatabase &, glitch::collada::SForce *); // slot +0x74 0x2d1ba6
    virtual glitch::collada::CLightSceneNode *getExternalLightSceneNode(const glitch::collada::CColladaDatabase &, const boost::intrusive_ptr<const glitch::video::CMaterial> &, unsigned short, unsigned int, const char *); // slot +0x78 0x2d1b00
    virtual glitch::collada::CLightSceneNode *getExternalLightSceneNode(const glitch::collada::CColladaDatabase &, const boost::intrusive_ptr<const glitch::video::CMaterialRenderer> &, unsigned short, unsigned int, const char *); // slot +0x7C 0x2d1af4
};
}}
SIZE_IS(glitch::collada::CColladaFactory, 0x4); // estimated

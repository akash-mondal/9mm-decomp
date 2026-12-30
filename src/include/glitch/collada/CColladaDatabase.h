#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/collada/CResFile.h"
#include "glitch/collada/SChannel.h"

namespace glitch { namespace collada {
// size 0x8
struct CColladaDatabase {
    ~CColladaDatabase(); // 0x2b71b6
    FORCE_INLINE CColladaDatabase(const glitch::collada::CColladaDatabase &other) : m_resFile(other.m_resFile), m_colladaFactory(other.m_colladaFactory) { if (m_resFile && m_resFile->m_refCounter) m_resFile->grab(); }
    FORCE_INLINE CColladaDatabase(glitch::collada::CResFile *resFile, glitch::collada::CColladaFactory *factory) : m_resFile(resFile), m_colladaFactory(factory) { if (m_resFile && m_resFile->m_refCounter) m_resFile->m_refCounter = m_resFile->m_refCounter + 1; }
    FORCE_INLINE explicit CColladaDatabase(glitch::collada::CResFile *resFile) : m_resFile(resFile), m_colladaFactory(&DefaultFactory) { if (m_resFile) m_resFile->m_refCounter = m_resFile->m_refCounter + 1; }
    CColladaDatabase(const char *, glitch::collada::CColladaFactory *); // 0x2b8210
    CColladaDatabase(glitch::io::IReadFile *, glitch::collada::CColladaFactory *); // 0x2b8258
    void linkInstanceMaterial(glitch::collada::SInstanceMaterial *) const; // 0x2b6cc6
    const glitch::collada::SAnimation *getAnimation(int) const; // 0x2b6ce2
    glitch::collada::SGeometry *getGeometry(int) const; // 0x2b6cfc
    glitch::collada::SController *getController(int) const; // 0x2b6d16
    glitch::collada::SEmitter *getEmitter(int) const; // 0x2b6d32
    glitch::collada::CLightSceneNode *getExternalLightSceneNode(const boost::intrusive_ptr<const glitch::video::CMaterial> &, unsigned short, unsigned int, const char *) const; // 0x2b6d4e
    glitch::collada::CLightSceneNode *getExternalLightSceneNode(const boost::intrusive_ptr<const glitch::video::CMaterialRenderer> &, unsigned short, unsigned int, const char *) const; // 0x2b6d92
    boost::intrusive_ptr<glitch::video::CMaterialRenderer> constructEffect(glitch::video::IVideoDriver *, glitch::collada::SEffect *, glitch::collada::CRootSceneNode *) const; // 0x2b6dd6
    glitch::collada::particle_system::CForceSceneNode *constructForce(glitch::collada::SForce *, glitch::collada::CRootSceneNode *) const; // 0x2b6e4a
    boost::intrusive_ptr<glitch::collada::IMesh> constructModularSkin(glitch::collada::SInstanceModularSkin *, glitch::collada::CRootSceneNode *) const; // 0x2b6eaa
    boost::intrusive_ptr<glitch::collada::IMesh> constructSkin(glitch::video::IVideoDriver *, glitch::collada::SController *, glitch::collada::CRootSceneNode *) const; // 0x2b6f1a
    boost::intrusive_ptr<glitch::collada::IMesh> constructMorph(glitch::video::IVideoDriver *, glitch::collada::SController *, glitch::collada::CRootSceneNode *) const; // 0x2b6f8e
    boost::intrusive_ptr<glitch::collada::IMesh> constructController(glitch::video::IVideoDriver *, glitch::collada::SController *, glitch::collada::CRootSceneNode *) const; // 0x2b7002
    glitch::collada::CSceneNodeAnimator *constructAnimator() const; // 0x2b7072
    glitch::collada::CCameraSceneNode *constructCamera(glitch::collada::SCamera *, glitch::collada::CRootSceneNode *) const; // 0x2b7130
    glitch::collada::CLightSceneNode *constructLight(glitch::collada::SLight *, glitch::collada::CRootSceneNode *) const; // 0x2b7176
    const glitch::collada::SAnimationClip *getAnimationClip(int) const; // 0x2b7236
    const glitch::collada::SLibraryAnimationClips *getAnimationClipLibrary() const; // 0x2b7252
    const char *getVersion() const; // 0x2b7266
    static const glitch::collada::CAnimationTrackEx *getAnimationTrackEx(const glitch::collada::SAnimation *); // 0x2b7278
    glitch::collada::SAnimationSegment *getAnimationSegment(int) const; // 0x2b76d2
    glitch::collada::CCameraSceneNode *constructCamera(const char *, glitch::collada::CRootSceneNode *) const; // 0x2b771c
    boost::intrusive_ptr<glitch::collada::IMesh> constructGeometry(glitch::video::IVideoDriver *, glitch::collada::SGeometry *) const; // 0x2b7794
    static glitch::collada::CSceneNodeAnimator *constructAnimator(const char *, glitch::collada::CColladaFactory *); // 0x2b7816
    glitch::collada::SAnimation *getAnimation(const char *, glitch::collada::SChannel::Type, const char *) const; // 0x2b78b2
    glitch::collada::SEffect *getEffect(const char *) const; // 0x2b792e
    glitch::collada::SAnimation *getAnimation(const char *) const; // 0x2b7984
    glitch::collada::SNode *getNode(const char *, glitch::collada::SNode &) const; // 0x2b79d4
    glitch::collada::SNode *getNode(const char *) const; // 0x2b7a42
    glitch::collada::SAnimation *getAnimation(const char *, glitch::collada::SChannel::Type, unsigned char) const; // 0x2b7ab2
    glitch::collada::SAnimation *getBlendableAnimation(const glitch::collada::SChannel *) const; // 0x2b7bb2
    boost::intrusive_ptr<glitch::collada::IMesh> constructController(glitch::video::IVideoDriver *, const char *, glitch::collada::CRootSceneNode *) const; // 0x2b7be4
    glitch::collada::CLightSceneNode *constructLight(const char *, glitch::collada::CRootSceneNode *) const; // 0x2b7c64
    boost::intrusive_ptr<glitch::collada::IMesh> constructGeometry(glitch::video::IVideoDriver *, const char *) const; // 0x2b7cdc
    boost::intrusive_ptr<glitch::collada::IMesh> constructGeometry(glitch::video::IVideoDriver *, const char *, const char *) const; // 0x2b7d4e
    glitch::collada::CCoronasSceneNode *constructCoronas(const char *, glitch::video::IVideoDriver *, glitch::collada::CRootSceneNode *) const; // 0x2b7e72
    glitch::collada::CCoronasSceneNode *constructCoronas(glitch::collada::SInstanceCoronas *, glitch::video::IVideoDriver *, glitch::collada::CRootSceneNode *) const; // 0x2b7ef4
    glitch::collada::particle_system::CForceSceneNode *constructForce(const char *, glitch::collada::CRootSceneNode *) const; // 0x2b7f74
    glitch::collada::CParticleSystemSceneNode *constructEmitter(const char *, glitch::video::IVideoDriver *, glitch::res::vector<glitch::res::String> *, glitch::collada::CRootSceneNode *) const; // 0x2b7fec
    glitch::collada::CParticleSystemSceneNode *constructEmitter(glitch::collada::SInstanceEmitter *, glitch::video::IVideoDriver *, glitch::collada::CRootSceneNode *) const; // 0x2b8072
    glitch::collada::CGlitchNewParticleSystemSceneNode *constructGNPSEmitter(const char *, glitch::video::IVideoDriver *, glitch::res::vector<glitch::res::String> *, glitch::collada::CRootSceneNode *) const; // 0x2b80fc
    glitch::collada::CGlitchNewParticleSystemSceneNode *constructGNPSEmitter(glitch::collada::SInstanceGNPSEmitter *, glitch::video::IVideoDriver *, glitch::collada::CRootSceneNode *) const; // 0x2b8186
    glitch::collada::SMaterial *getMaterial(const char *, const char *) const; // 0x2b82a8
    boost::intrusive_ptr<glitch::collada::IMesh> constructController(glitch::video::IVideoDriver *, glitch::collada::SInstanceController *, glitch::collada::CRootSceneNode *, bool) const; // 0x2b833e
    boost::intrusive_ptr<glitch::collada::IMesh> constructGeometry(glitch::video::IVideoDriver *, glitch::collada::SInstanceGeometry *, glitch::collada::CRootSceneNode *) const; // 0x2b8522
    glitch::collada::CSceneNode *constructNode(glitch::video::IVideoDriver *, glitch::collada::SNode *, glitch::collada::CRootSceneNode *) const; // 0x2b86de
    glitch::collada::CRootSceneNode *constructVisualScene(glitch::video::IVideoDriver *, glitch::collada::SVisualScene *, glitch::collada::CRootSceneNode *) const; // 0x2b8b94
    glitch::collada::CRootSceneNode *constructVisualScene(glitch::video::IVideoDriver *, const char *, glitch::collada::CRootSceneNode *) const; // 0x2b8c3e
    glitch::collada::CRootSceneNode *constructScene(glitch::video::IVideoDriver *) const; // 0x2b8cc2
    glitch::collada::CRootSceneNode *constructScene(glitch::video::IVideoDriver *, bool) const; // 0x2b8d5c
    static glitch::collada::CRootSceneNode *constructScene(glitch::video::IVideoDriver *, const char *, glitch::collada::CColladaFactory *); // 0x2b8dc0
    boost::intrusive_ptr<glitch::video::CMaterialRenderer> constructEffect(glitch::video::IVideoDriver *, const char *, glitch::collada::CRootSceneNode *) const; // 0x2b8e6a
    void *find(const char *, unsigned int &) const; // 0x2b8f22
    boost::intrusive_ptr<glitch::video::CMaterial> constructMaterial(glitch::video::IVideoDriver *, glitch::collada::SMaterial *, glitch::collada::CRootSceneNode *) const; // 0x2b91ea
    boost::intrusive_ptr<glitch::video::CMaterial> constructMaterial(glitch::video::IVideoDriver *, const char *, glitch::collada::CRootSceneNode *) const; // 0x2b93ca
    boost::intrusive_ptr<glitch::video::CMaterial> constructMaterial(glitch::video::IVideoDriver *, int, glitch::collada::CRootSceneNode *) const; // 0x2b944a
    bool getDefaultValue(const char *, glitch::collada::SChannel::Type, void **, void *) const; // 0x2b9496
    bool getDefaultValue(const glitch::collada::SChannel *, void **) const; // 0x2b97a4
    HEADER_INLINE glitch::collada::CColladaDatabase &operator=(const glitch::collada::CColladaDatabase &); // 0x2ed724

    // the root of the loaded file
    FORCE_INLINE glitch::collada::SCollada *getCollada() const { return static_cast<glitch::collada::SCollada **>(m_resFile->m_file.m_unk_0)[8]; }

    static glitch::collada::CColladaFactory DefaultFactory; // 0x59872c

    glitch::collada::CResFile *m_resFile; // +0x0
    glitch::collada::CColladaFactory *m_colladaFactory; // +0x4
};

// base of everything that is made from a COLLADA file: its id in the file and the file
// size 0xC
struct IObject {
    FORCE_INLINE IObject(const glitch::collada::CColladaDatabase &database) : m_colladaDatabase(database) { static const char nullId[12] = ""; m_id = nullId + 4; }

    const char *m_id; // +0x0
    glitch::collada::CColladaDatabase m_colladaDatabase; // +0x4
};
}}
SIZE_IS(glitch::collada::CColladaDatabase, 0x8);
AT(glitch::collada::CColladaDatabase, m_resFile, 0x0);
AT(glitch::collada::CColladaDatabase, m_colladaFactory, 0x4);

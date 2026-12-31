#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/collada/IParticleSystemSceneNode.h"
#include "glitch/collada/CSceneNode.h"
#include "glitch/video/CMaterial.h"

namespace glitch { namespace collada {
// size 0x1AC
struct CRootSceneNode : glitch::collada::CSceneNode {
    struct CMaterialParameterInfo;
    struct SMaterialInfo;
    struct SURLLink;
    // size about 0x4 (never allocated alone)
    struct CMaterialParameterInfo {

        boost::intrusive_ptr<glitch::video::CMaterial> m_unk_0; // +0x0
    };
    // size about 0x8 (never allocated alone)
    struct SMaterialInfo {
        SMaterialInfo(glitch::collada::SMaterial *material, const boost::intrusive_ptr<glitch::video::CMaterial> &instance) : m_material(material), m_instance(instance) {}

        glitch::collada::SMaterial *m_material; // +0x0
        boost::intrusive_ptr<glitch::video::CMaterial> m_instance; // +0x4
    };
    // size about 0x14 (never allocated alone)
    struct SURLLink {
        enum E_TARGET { ET_MATERIAL = 0, ET_MATERIAL_RENDERER = 1 };

        E_TARGET m_targetType; // +0x0
        const char *m_url; // +0x4
        union { glitch::video::CMaterial *m_material; glitch::video::CMaterialRenderer *m_materialRenderer; }; // +0x8
        unsigned short m_parameter; // +0xC
        unsigned int m_arrayIndex; // +0x10
    };
    virtual void serializeAttributes(glitch::io::IAttributes *, glitch::io::SAttributeReadWriteOptions *) const; // slot +0x00 0x2e9a02
    virtual void deserializeAttributes(glitch::io::IAttributes *, glitch::io::SAttributeReadWriteOptions *); // slot +0x04 0x2e9762
    virtual ~CRootSceneNode(); // slot +0x08 0x2ea2c0
    virtual bool onRegisterSceneNode(); // slot +0x10 0x2e9904
    virtual void onAnimate(unsigned int); // slot +0x14 0x2e976c
    virtual char *getUID() const; // slot +0x54 0x2e96e6
    virtual boost::intrusive_ptr<glitch::video::CMaterial> getMaterial(unsigned int) const; // slot +0x84 0x2e9a5c
    virtual unsigned int getMaterialCount() const; // slot +0x88 0x2e9742
    virtual glitch::scene::E_SCENE_NODE_TYPE getType() const; // slot +0xBC 0x2e96fe

    CRootSceneNode(const glitch::collada::CColladaDatabase &); // 0x2e9ad4
    void attachParticleSystems(); // 0x2e9708
    void addURLToResolve(const boost::intrusive_ptr<glitch::video::CMaterial> &, unsigned short, unsigned int, const glitch::res::String &); // 0x2e97b6
    void addParticleSystem(glitch::collada::IParticleSystemSceneNode *); // 0x2e97fe
    void addLight(glitch::collada::CLightSceneNode *); // 0x2e9822
    void addMorphingMesh(glitch::collada::CMorphingMesh *); // 0x2e9846
    void addCamera(glitch::collada::CCameraSceneNode *); // 0x2e986a
    void attachCameras(); // 0x2e988e
    void attachSkin(glitch::collada::CSkinnedMesh *); // 0x2e98c6
    glitch::collada::CLightSceneNode *getLight(const char *); // 0x2e9966
    glitch::collada::IParticleSystemSceneNode *getParticleSystem(const char *); // 0x2e99b4
    void removeMorphingMesh(glitch::collada::CMorphingMesh *); // 0x2e9aa4
    glitch::collada::CMorphingMesh *getMorphingMesh(const char *); // 0x2e9c18
    boost::intrusive_ptr<glitch::video::CMaterial> hasMaterial(const char *) const; // 0x2e9c5e
    void addURLToResolve(const boost::intrusive_ptr<glitch::video::CMaterialRenderer> &, unsigned short, unsigned int, const glitch::res::String &); // 0x2e9cbc
    void resolveURLs(); // 0x2e9d04
    void attachSkin(); // 0x2e9e94
    void onPostLoad(); // 0x2e9ef0
    boost::intrusive_ptr<glitch::video::CMaterial> addMaterial(glitch::collada::SMaterial *, glitch::video::IVideoDriver *); // 0x2e9f48
    boost::intrusive_ptr<glitch::video::CMaterial> getMaterial(glitch::collada::SMaterial *, glitch::video::IVideoDriver *); // 0x2e9fd0
    boost::intrusive_ptr<glitch::video::CMaterial> addMaterial(const char *, glitch::video::IVideoDriver *); // 0x2ea05c
    boost::intrusive_ptr<glitch::video::CMaterial> getMaterial(const char *, glitch::video::IVideoDriver *); // 0x2ea0ca

    std::list<glitch::collada::IParticleSystemSceneNode *, glitch::core::SAllocator<glitch::collada::IParticleSystemSceneNode *> > m_unk_140; // +0x140
    std::list<glitch::collada::CSkinnedMesh *, glitch::core::SAllocator<glitch::collada::CSkinnedMesh *> > m_unk_148; // +0x148
    std::list<glitch::collada::CMorphingMesh *, glitch::core::SAllocator<glitch::collada::CMorphingMesh *> > m_unk_150; // +0x150
    std::list<glitch::collada::CCameraSceneNode *, glitch::core::SAllocator<glitch::collada::CCameraSceneNode *> > m_unk_158; // +0x158
    std::list<glitch::collada::CRootSceneNode::SMaterialInfo, glitch::core::SAllocator<glitch::collada::CRootSceneNode::SMaterialInfo> > m_unk_160; // +0x160
    std::list<boost::intrusive_ptr<glitch::collada::CImage>, glitch::core::SAllocator<boost::intrusive_ptr<glitch::collada::CImage> > > m_unk_168; // +0x168
    std::list<glitch::collada::CLightSceneNode *, glitch::core::SAllocator<glitch::collada::CLightSceneNode *> > m_unk_170; // +0x170
    std::map<glitch::collada::SAnimation *, std::vector<glitch::collada::CRootSceneNode::CMaterialParameterInfo, glitch::core::SAllocator<glitch::collada::CRootSceneNode::CMaterialParameterInfo> >, std::less<glitch::collada::SAnimation *>, glitch::core::SAllocator<std::pair<glitch::collada::SAnimation *const, std::vector<glitch::collada::CRootSceneNode::CMaterialParameterInfo, glitch::core::SAllocator<glitch::collada::CRootSceneNode::CMaterialParameterInfo> > > > > m_unk_178; // +0x178
    bool m_unk_190; // +0x190
    int m_unk_194; // +0x194
    unsigned int m_unk_198; // +0x198
    std::list<glitch::collada::CRootSceneNode::SURLLink, glitch::core::SAllocator<glitch::collada::CRootSceneNode::SURLLink> > m_unk_19C; // +0x19C
};
}}
SIZE_IS(glitch::collada::CRootSceneNode, 0x1AC);
AT(glitch::collada::CRootSceneNode, m_unk_148, 0x148);
AT(glitch::collada::CRootSceneNode, m_unk_170, 0x170);
AT(glitch::collada::CRootSceneNode, m_unk_19C, 0x19C);
SIZE_IS(glitch::collada::CRootSceneNode::CMaterialParameterInfo, 0x4); // estimated
AT(glitch::collada::CRootSceneNode::CMaterialParameterInfo, m_unk_0, 0x0);
SIZE_IS(glitch::collada::CRootSceneNode::SMaterialInfo, 0x8); // estimated
SIZE_IS(glitch::collada::CRootSceneNode::SURLLink, 0x14); // estimated

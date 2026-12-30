#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/collada/CColladaDatabase.h"
#include "glitch/scene/CMeshBuffer.h"
#include "glitch/scene/ISceneNode.h"

namespace glitch { namespace collada {
// size about 0x168 (never allocated alone)
struct IParticleSystemSceneNode : glitch::scene::ISceneNode {
    virtual void serializeAttributes(glitch::io::IAttributes *, glitch::io::SAttributeReadWriteOptions *) const; // slot +0x00 0x3d18bc
    virtual void deserializeAttributes(glitch::io::IAttributes *, glitch::io::SAttributeReadWriteOptions *); // slot +0x04 0x3d18c6
    virtual ~IParticleSystemSceneNode(); // slot +0x08 0x3d1b56
    virtual bool onRegisterSceneNode() = 0; // slot +0x10
    virtual void onAnimate(unsigned int) = 0; // slot +0x14
    virtual const glitch::core::aabbox3df &getTransformedBoundingBox() const = 0; // slot +0x34
    virtual char *getUID() const = 0; // slot +0x54
    virtual boost::intrusive_ptr<glitch::video::CMaterial> getMaterial(unsigned int) const; // slot +0x84 0x3d1880
    virtual unsigned int getMaterialCount() const; // slot +0x88 0x3d18a4
    virtual glitch::scene::E_SCENE_NODE_TYPE getType() const = 0; // slot +0xBC
    virtual glitch::scene::ISceneNode *clone(); // slot +0xC0 0x3d1878
    virtual void initParticleSystem(glitch::video::IVideoDriver *, bool) = 0; // slot +0xF4
    virtual int getParticleCount() const = 0; // slot +0xF8
    virtual void *getParticleSystemParameter(const char *) = 0; // slot +0xFC
    virtual void setParticleMesh(boost::intrusive_ptr<glitch::scene::CMeshBuffer>) = 0; // slot +0x100
    virtual void init() = 0; // slot +0x104
    virtual void attach(glitch::scene::ISceneNode *) = 0; // slot +0x108

    IParticleSystemSceneNode(const glitch::collada::CColladaDatabase &, glitch::res::vector<glitch::res::String> *, glitch::collada::CRootSceneNode *); // 0x3d18d0
    HEADER_INLINE void addMaterial(glitch::collada::SMaterial &, glitch::video::IVideoDriver *); // 0x2c4a72

    const char *m_unk_118; // +0x118
    glitch::collada::CColladaDatabase m_colladaDatabase; // +0x11C
    bool m_unk_124; // +0x124
    bool m_unk_125; // +0x125
    bool m_unk_126; // +0x126
    bool m_unk_127; // +0x127
    boost::intrusive_ptr<glitch::scene::CMeshBuffer> m_referenceCounted; // +0x128
    unsigned int m_unk_12C; // +0x12C
    glitch::core::matrix4 *m_unk_130; // +0x130
    glitch::core::aabbox3df *m_transformedBoundingBox; // +0x134
    glitch::res::vector<glitch::res::String> *m_unk_138; // +0x138
    glitch::collada::CRootSceneNode *m_rootSceneNode; // +0x13C
    std::vector<boost::intrusive_ptr<glitch::video::CMaterial>, glitch::core::SAllocator<boost::intrusive_ptr<glitch::video::CMaterial> > > m_unk_140; // +0x140
    std::vector<glitch::collada::particle_system::CForceSceneNode *, glitch::core::SAllocator<glitch::collada::particle_system::CForceSceneNode *> > m_unk_14C; // +0x14C
    bool m_unk_158; // +0x158
    int m_unk_15C; // +0x15C
};
}}
SIZE_IS(glitch::collada::IParticleSystemSceneNode, 0x168); // estimated
AT(glitch::collada::IParticleSystemSceneNode, m_unk_118, 0x118);
AT(glitch::collada::IParticleSystemSceneNode, m_unk_130, 0x130);
AT(glitch::collada::IParticleSystemSceneNode, m_unk_15C, 0x15C);

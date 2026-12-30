#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/collada/IParticleSystemSceneNode.h"

namespace glitch { namespace collada {
// size 0x180
struct CParticleSystemSceneNode : glitch::collada::IParticleSystemSceneNode {
    virtual ~CParticleSystemSceneNode(); // slot +0x08 0x2de2a4
    virtual bool onRegisterSceneNode(); // slot +0x10 0x2de300
    virtual void onAnimate(unsigned int); // slot +0x14 0x2ddec0
    virtual void render(void *); // slot +0x1C 0x2de6e6
    virtual const glitch::core::aabbox3df &getBoundingBox() const; // slot +0x30 0x2de0ce
    virtual const glitch::core::aabbox3df &getTransformedBoundingBox() const; // slot +0x34 0x2dde90
    virtual char *getUID() const; // slot +0x54 0x2dde76
    virtual glitch::scene::E_SCENE_NODE_TYPE getType() const; // slot +0xBC 0x2dde86
    virtual void initParticleSystem(glitch::video::IVideoDriver *, bool); // slot +0xF4 0x2ded5c
    virtual int getParticleCount() const; // slot +0xF8 0x2dde9e
    HEADER_INLINE virtual void *getParticleSystemParameter(const char *); // slot +0xFC 0x2e18a6
    virtual void setParticleMesh(boost::intrusive_ptr<glitch::scene::CMeshBuffer>); // slot +0x100 0x2deb0e
    virtual void init(); // slot +0x104 0x2de3aa
    virtual void attach(glitch::scene::ISceneNode *); // slot +0x108 0x2ddfe4

    CParticleSystemSceneNode(const glitch::collada::CColladaDatabase &, glitch::collada::SEmitter &, glitch::res::vector<glitch::res::String> *, glitch::collada::CRootSceneNode *); // 0x2ddf58
    static void deleteSharedBuffer(); // 0x2de69e

    static boost::intrusive_ptr<glitch::scene::CMeshBuffer> BillboardMeshBuffer; // 0x598730
    static int BillboardMaxParticles; // 0x51aaec
    static boost::intrusive_ptr<glitch::video::IBuffer> OutBillboardIndexBuffer; // 0x598734

    glitch::ps::IParticleSystem<glitch::ps::SParticle> *m_unk_160; // +0x160
    bool m_unk_164; // +0x164
    glitch::video::IVideoDriver *m_videoDriver; // +0x168
    unsigned int m_unk_16C; // +0x16C
    char pad_170[4]; // +0x170
    glitch::collada::SEmitter *m_emitter; // +0x174
};
}}
SIZE_IS(glitch::collada::CParticleSystemSceneNode, 0x180);
AT(glitch::collada::CParticleSystemSceneNode, m_unk_160, 0x160);
AT(glitch::collada::CParticleSystemSceneNode, m_videoDriver, 0x168);
AT(glitch::collada::CParticleSystemSceneNode, m_emitter, 0x174);

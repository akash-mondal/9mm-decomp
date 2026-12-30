#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/collada/IParticleSystemSceneNode.h"

namespace glitch { namespace collada {
// size 0x180
struct CGlitchNewParticleSystemSceneNode : glitch::collada::IParticleSystemSceneNode {
    virtual ~CGlitchNewParticleSystemSceneNode(); // slot +0x08 0x3c7e6e
    virtual bool onRegisterSceneNode(); // slot +0x10 0x3c798a
    virtual void onAnimate(unsigned int); // slot +0x14 0x3c7ca8
    virtual void render(void *); // slot +0x1C 0x3c83a8
    virtual const glitch::core::aabbox3df &getBoundingBox() const; // slot +0x30 0x3c7a56
    virtual const glitch::core::aabbox3df &getTransformedBoundingBox() const; // slot +0x34 0x3c78ac
    virtual char *getUID() const; // slot +0x54 0x3c7892
    virtual glitch::scene::E_SCENE_NODE_TYPE getType() const; // slot +0xBC 0x3c78a2
    virtual void initParticleSystem(glitch::video::IVideoDriver *, bool); // slot +0xF4 0x3c87d0
    virtual int getParticleCount() const; // slot +0xF8 0x3c7a34
    virtual void *getParticleSystemParameter(const char *); // slot +0xFC 0x3c7ba4
    virtual void setParticleMesh(boost::intrusive_ptr<glitch::scene::CMeshBuffer>); // slot +0x100 0x3c7d8a
    virtual void init(); // slot +0x104 0x3c7eca
    virtual void attach(glitch::scene::ISceneNode *); // slot +0x108 0x3c7bbe

    CGlitchNewParticleSystemSceneNode(const glitch::collada::CColladaDatabase &, glitch::collada::SGNPSEmitter &, glitch::res::vector<glitch::res::String> *, glitch::collada::CRootSceneNode *); // 0x3c78ba
    static void deleteSharedBuffer(); // 0x3c8360

    static boost::intrusive_ptr<glitch::scene::CMeshBuffer> BillboardMeshBuffer; // 0x599068
    static int BillboardMaxParticles; // 0x51d2d8
    static boost::intrusive_ptr<glitch::video::IBuffer> OutBillboardIndexBuffer; // 0x59906c

    glitch::ps::IParticleSystem<glitch::ps::GNPSParticle> *m_unk_160; // +0x160
    glitch::collada::SGNPSEmitter *m_sgnpsEmitter; // +0x164
    glitch::core::matrix4 *m_unk_168; // +0x168
    bool m_unk_16C; // +0x16C
    glitch::video::IVideoDriver *m_videoDriver; // +0x170
    unsigned int m_unk_174; // +0x174
};
}}
SIZE_IS(glitch::collada::CGlitchNewParticleSystemSceneNode, 0x180);
AT(glitch::collada::CGlitchNewParticleSystemSceneNode, m_unk_160, 0x160);
AT(glitch::collada::CGlitchNewParticleSystemSceneNode, m_unk_16C, 0x16C);
AT(glitch::collada::CGlitchNewParticleSystemSceneNode, m_unk_174, 0x174);

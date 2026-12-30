#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/scene/ISceneNode.h"

namespace glitch { namespace scene {
// size 0x15C
struct CSkyBoxSceneNode : glitch::scene::ISceneNode {
    HEADER_INLINE virtual ~CSkyBoxSceneNode(); // slot +0x08 0x35f2ac
    virtual bool onRegisterSceneNode(); // slot +0x10 0x35e2f8
    virtual void render(void *); // slot +0x1C 0x35e35e
    virtual const glitch::core::aabbox3df &getBoundingBox() const; // slot +0x30 0x35e2be
    virtual boost::intrusive_ptr<glitch::video::CMaterial> getMaterial(unsigned int) const; // slot +0x84 0x35e2d6
    virtual unsigned int getMaterialCount() const; // slot +0x88 0x35e2cc
    virtual glitch::scene::E_SCENE_NODE_TYPE getType() const; // slot +0xBC 0x35e2b4
    virtual glitch::scene::CSkyBoxSceneNode *clone(glitch::scene::ISceneNode *, glitch::scene::CSceneManager *); // slot +0xF4 0x35f030

    CSkyBoxSceneNode(glitch::video::IVideoDriver *, const boost::intrusive_ptr<glitch::video::ITexture> &, const boost::intrusive_ptr<glitch::video::ITexture> &, const boost::intrusive_ptr<glitch::video::ITexture> &, const boost::intrusive_ptr<glitch::video::ITexture> &, const boost::intrusive_ptr<glitch::video::ITexture> &, const boost::intrusive_ptr<glitch::video::ITexture> &, int); // 0x35e748

    float m_boundingBox; // +0x118
    float m_unk_11C; // +0x11C
    float m_unk_120; // +0x120
    float m_unk_124; // +0x124
    float m_unk_128; // +0x128
    float m_unk_12C; // +0x12C
    boost::intrusive_ptr<glitch::video::CVertexStreams> m_vertexStreams; // +0x130
    glitch::ISharedMemoryBlockHeader<glitch::video::CMaterial> *m_unk_134[6]; // +0x134
    boost::intrusive_ptr<glitch::video::CMaterialVertexAttributeMap> m_unk_14C; // +0x14C
    unsigned short m_unk_150; // +0x150
};
}}
SIZE_IS(glitch::scene::CSkyBoxSceneNode, 0x15C);
AT(glitch::scene::CSkyBoxSceneNode, m_boundingBox, 0x118);
AT(glitch::scene::CSkyBoxSceneNode, m_unk_128, 0x128);
AT(glitch::scene::CSkyBoxSceneNode, m_unk_150, 0x150);

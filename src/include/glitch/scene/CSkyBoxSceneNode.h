#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/core/aabbox3d.h"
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
    virtual glitch::scene::CSkyBoxSceneNode *clone(glitch::scene::ISceneNode * = 0, glitch::scene::CSceneManager * = 0); // slot +0xF4 0x35f030

    CSkyBoxSceneNode(glitch::video::IVideoDriver *, const boost::intrusive_ptr<glitch::video::ITexture> &, const boost::intrusive_ptr<glitch::video::ITexture> &, const boost::intrusive_ptr<glitch::video::ITexture> &, const boost::intrusive_ptr<glitch::video::ITexture> &, const boost::intrusive_ptr<glitch::video::ITexture> &, const boost::intrusive_ptr<glitch::video::ITexture> &, int); // 0x35e748

    glitch::core::aabbox3df m_boundingBox; // +0x118
    boost::intrusive_ptr<glitch::video::CVertexStreams> m_vertexStreams; // +0x130
    boost::intrusive_ptr<glitch::video::CMaterial> m_unk_134[6]; // +0x134
    boost::intrusive_ptr<glitch::video::CMaterialVertexAttributeMap> m_unk_14C; // +0x14C
    unsigned short m_unk_150; // +0x150
};
}}
SIZE_IS(glitch::scene::CSkyBoxSceneNode, 0x15C);
AT(glitch::scene::CSkyBoxSceneNode, m_boundingBox, 0x118);
AT(glitch::scene::CSkyBoxSceneNode, m_unk_134, 0x134);
AT(glitch::scene::CSkyBoxSceneNode, m_unk_150, 0x150);

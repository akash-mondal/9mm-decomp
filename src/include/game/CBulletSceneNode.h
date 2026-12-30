#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/core/vector3d.h"
#include "glitch/scene/ISceneNode.h"

// size 0x164
struct CBulletSceneNode : glitch::scene::ISceneNode {
    virtual ~CBulletSceneNode(); // slot +0x08 0x118f1a
    virtual bool onRegisterSceneNode(); // slot +0x10 0x118ba0
    virtual void onAnimate(unsigned int); // slot +0x14 0x118bf8
    virtual void render(void *); // slot +0x1C 0x119078
    HEADER_INLINE virtual const glitch::core::aabbox3df &getBoundingBox() const; // slot +0x30 0x119bc4
    virtual boost::intrusive_ptr<glitch::video::CMaterial> getMaterial(unsigned int) const; // slot +0x84 0x118b82
    virtual unsigned int getMaterialCount() const; // slot +0x88 0x118b78
    HEADER_INLINE virtual glitch::scene::E_SCENE_NODE_TYPE getType() const; // slot +0xBC 0x119bba
    HEADER_INLINE virtual void setBoundingBox(const glitch::core::aabbox3df &); // slot +0xF4 0x119bd2

    CBulletSceneNode(glitch::scene::ISceneNode *); // 0x1194a6
    void setDirection(const glitch::core::vector3df &); // 0x118c02
    void initNode(const boost::intrusive_ptr<glitch::video::ITexture> &, int, int); // 0x118d20

    glitch::core::aabbox3df m_boundingBox; // +0x118
    boost::intrusive_ptr<glitch::video::CMaterial> m_unk_130; // +0x130
    boost::intrusive_ptr<glitch::video::CVertexStreams> m_vertexStreams; // +0x134
    boost::intrusive_ptr<glitch::video::IBuffer> m_unk_138; // +0x138
    boost::intrusive_ptr<glitch::video::IBuffer> m_unk_13C; // +0x13C
    glitch::scene::ISceneNode *m_sceneNode; // +0x140
    bool m_unk_144; // +0x144
    float m_unk_148; // +0x148
    float m_unk_14C; // +0x14C
    glitch::core::vector3df m_unk_150; // +0x150
};
SIZE_IS(CBulletSceneNode, 0x164);
AT(CBulletSceneNode, m_boundingBox, 0x118);
AT(CBulletSceneNode, m_unk_13C, 0x13C);
AT(CBulletSceneNode, m_unk_150, 0x150);

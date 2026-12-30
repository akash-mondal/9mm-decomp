#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/core/aabbox3d.h"
#include "glitch/core/vector2d.h"
#include "glitch/video/SColor.h"
#include "glitch/scene/ISceneNode.h"

// size 0x168
struct CPlaneSceneNode : glitch::scene::ISceneNode {
    virtual ~CPlaneSceneNode(); // slot +0x08 0x129272
    virtual bool onRegisterSceneNode(); // slot +0x10 0x12859c
    virtual void render(void *); // slot +0x1C 0x12865c
    HEADER_INLINE virtual const glitch::core::aabbox3df &getBoundingBox() const; // slot +0x30 0x129528
    virtual boost::intrusive_ptr<glitch::video::CMaterial> getMaterial(unsigned int) const; // slot +0x84 0x128422
    HEADER_INLINE virtual glitch::scene::E_SCENE_NODE_TYPE getType() const; // slot +0xBC 0x12951e
    virtual bool getMaterialCount(); // slot +0xF4 0x128418
    HEADER_INLINE virtual void setBoundingBox(const glitch::core::aabbox3df &); // slot +0xF8 0x129536

    CPlaneSceneNode(int); // 0x128454
    void UpdateVertexBuffer(); // 0x1283aa
    void GenerateBoxIndices(); // 0x1287bc
    void SetFaceType(int); // 0x1288ea
    void GenerateBoxVertices(); // 0x128902
    void ChangeColor(const glitch::video::SColor &); // 0x128a64
    void ChangeSize(const glitch::core::vector2df &); // 0x128a8e
    void Init(); // 0x128ac2

    glitch::core::vector2df m_unk_118; // +0x118
    glitch::video::SColor m_gameObject; // +0x120
    int m_unk_124; // +0x124
    glitch::core::aabbox3df m_boundingBox; // +0x128
    boost::intrusive_ptr<glitch::video::CMaterial> m_unk_140; // +0x140
    boost::intrusive_ptr<glitch::video::CMaterial> m_unk_144; // +0x144
    boost::intrusive_ptr<glitch::video::CVertexStreams> m_unk_148; // +0x148
    boost::intrusive_ptr<glitch::video::IBuffer> m_unk_14C; // +0x14C
    boost::intrusive_ptr<glitch::video::IBuffer> m_unk_150; // +0x150
    boost::intrusive_ptr<glitch::video::CMaterialVertexAttributeMap> m_unk_154; // +0x154
    boost::intrusive_ptr<glitch::video::CMaterialVertexAttributeMap> m_unk_158; // +0x158
    int m_unk_15C; // +0x15C
};
SIZE_IS(CPlaneSceneNode, 0x168);
AT(CPlaneSceneNode, m_unk_118, 0x118);
AT(CPlaneSceneNode, m_unk_148, 0x148);
AT(CPlaneSceneNode, m_unk_15C, 0x15C);

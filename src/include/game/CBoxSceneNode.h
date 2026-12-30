#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/core/vector3d.h"
#include "glitch/scene/ISceneNode.h"

// size 0x198
struct CBoxSceneNode : glitch::scene::ISceneNode {
    virtual ~CBoxSceneNode() throw(); // slot +0x08 0x11885c
    virtual bool onRegisterSceneNode(); // slot +0x10 0x1176ee
    virtual void render(void *); // slot +0x1C 0x117858
    HEADER_INLINE virtual const glitch::core::aabbox3df &getBoundingBox() const; // slot +0x30 0x118a9c
    virtual boost::intrusive_ptr<glitch::video::CMaterial> getMaterial(unsigned int) const; // slot +0x84 0x117580
    HEADER_INLINE virtual glitch::scene::E_SCENE_NODE_TYPE getType() const; // slot +0xBC 0x118a92
    virtual int getMaterialCount(); // slot +0xF4 0x117576
    HEADER_INLINE virtual void setBoundingBox(const glitch::core::aabbox3df &); // slot +0xF8 0x118aaa

    CBoxSceneNode(int); // 0x1175aa
    void UpdateVertexBuffer(); // 0x117502
    void GenerateBoxIndices(); // 0x117ace
    void SetFaceType(int, int); // 0x117cd8
    void GenerateBoxVertices(); // 0x117d10
    void ChangeFaceColor(int, const glitch::video::SColor &); // 0x1180a6
    void ChangeSize(const glitch::core::vector3df &); // 0x1180e8
    void Init(bool); // 0x118124

    glitch::core::vector3df m_unk_118; // +0x118
    int m_unk_124[18]; // +0x124
    boost::intrusive_ptr<glitch::video::CMaterial> m_unk_16C; // +0x16C
    boost::intrusive_ptr<glitch::video::CMaterial> m_unk_170; // +0x170
    boost::intrusive_ptr<glitch::video::CVertexStreams> m_unk_174; // +0x174
    boost::intrusive_ptr<glitch::video::IBuffer> m_unk_178; // +0x178
    boost::intrusive_ptr<glitch::video::IBuffer> m_unk_17C; // +0x17C
    boost::intrusive_ptr<glitch::video::IBuffer> m_unk_180; // +0x180
    int m_unk_184; // +0x184
    int m_unk_188; // +0x188
    bool m_unk_18C; // +0x18C
};
SIZE_IS(CBoxSceneNode, 0x198);
AT(CBoxSceneNode, m_unk_118, 0x118);
AT(CBoxSceneNode, m_unk_18C, 0x18C);

#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/core/dimension2d.h"
#include "glitch/scene/IBillboardSceneNode.h"

namespace glitch { namespace scene {
// size 0x1DC
struct CBillboardSceneNode : glitch::scene::IBillboardSceneNode {
    HEADER_INLINE virtual ~CBillboardSceneNode(); // slot +0x00 0x33bdd4
    virtual void setSize(const glitch::core::dimension2df &); // slot +0x08 0x33ad8a
    virtual const glitch::core::dimension2df &getSize() const; // slot +0x0C 0x33ae44
    virtual void setColor(const glitch::video::SColor &); // slot +0x10 0x33ae52
    virtual void setColor(const glitch::video::SColor &, const glitch::video::SColor &); // slot +0x14 0x33ae7e
    virtual void getColor(glitch::video::SColor &, glitch::video::SColor &) const; // slot +0x18 0x33aeae
    virtual bool onRegisterSceneNode(); // slot +0x1C 0x33ad1e
    virtual void render(void *); // slot +0x20 0x33b06c
    virtual const glitch::core::aabbox3df &getBoundingBox() const; // slot +0x24 0x33ad7c
    virtual boost::intrusive_ptr<glitch::video::CMaterial> *getMaterial(unsigned int); // slot +0x28 0x33ae22
    virtual unsigned int getMaterialCount() const; // slot +0x2C 0x33ae3a
    virtual void serializeAttributes(glitch::io::IAttributes *, glitch::io::SAttributeReadWriteOptions *) const; // slot +0x30 0x33aed6
    virtual void deserializeAttributes(glitch::io::IAttributes *, glitch::io::SAttributeReadWriteOptions *); // slot +0x34 0x33af9a
    HEADER_INLINE virtual glitch::scene::E_SCENE_NODE_TYPE getType() const; // slot +0x38 0x33bb38
    virtual glitch::scene::ISceneNode *clone(); // slot +0x3C 0x33ba86

    CBillboardSceneNode(glitch::video::IVideoDriver *, int, const glitch::core::vector3df &, const glitch::core::dimension2df &, glitch::video::SColor, glitch::video::SColor); // 0x33b832
    void setMaterial(const boost::intrusive_ptr<glitch::video::CMaterial> &); // 0x33b036

    glitch::core::dimension2df m_size; // +0x11C
    float m_boundingBox; // +0x124
    float m_unk_128; // +0x128
    float m_unk_12C; // +0x12C
    float m_unk_130; // +0x130
    float m_unk_134; // +0x134
    float m_unk_138; // +0x138
    boost::intrusive_ptr<glitch::video::CMaterial> m_material; // +0x13C
    float m_unk_140; // +0x140
    float m_unk_144; // +0x144
    float m_unk_148; // +0x148
    float m_unk_14C; // +0x14C
    float m_unk_150; // +0x150
    float m_unk_154; // +0x154
    float m_unk_158; // +0x158
    float m_unk_15C; // +0x15C
    CGameObject *m_shade_Down; // +0x160
    float m_unk_164; // +0x164
    float m_unk_168; // +0x168
    float m_unk_16C; // +0x16C
    float m_unk_170; // +0x170
    int m_unk_174; // +0x174
    float m_unk_178; // +0x178
    float m_unk_17C; // +0x17C
    float m_unk_180; // +0x180
    CGameObject *m_shade_Top; // +0x184
    float m_unk_188; // +0x188
    float m_unk_18C; // +0x18C
    float m_unk_190; // +0x190
    int m_unk_194; // +0x194
    float m_unk_198; // +0x198
    float m_unk_19C; // +0x19C
    float m_unk_1A0; // +0x1A0
    float m_unk_1A4; // +0x1A4
    CGameObject *m_unk_1A8; // +0x1A8
    float m_unk_1AC; // +0x1AC
    float m_unk_1B0; // +0x1B0
    float m_unk_1B4; // +0x1B4
    int m_unk_1B8; // +0x1B8
    int m_unk_1BC; // +0x1BC
    float m_unk_1C0; // +0x1C0
    float m_unk_1C4; // +0x1C4
    float m_unk_1C8; // +0x1C8
    CGameObject *m_unk_1CC; // +0x1CC
    boost::intrusive_ptr<glitch::video::CVertexStreams> m_unk_1D0; // +0x1D0
};
}}
SIZE_IS(glitch::scene::CBillboardSceneNode, 0x1DC);
AT(glitch::scene::CBillboardSceneNode, m_size, 0x11C);
AT(glitch::scene::CBillboardSceneNode, m_unk_178, 0x178);
AT(glitch::scene::CBillboardSceneNode, m_unk_1D0, 0x1D0);

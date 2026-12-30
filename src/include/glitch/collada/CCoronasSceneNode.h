#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/core/dimension2d.h"
#include "glitch/scene/ISceneNode.h"

namespace glitch { namespace collada {
// size 0x1F4
struct CCoronasSceneNode : glitch::scene::ISceneNode {
    virtual void serializeAttributes(glitch::io::IAttributes *, glitch::io::SAttributeReadWriteOptions *) const; // slot +0x00 0x3c39be
    virtual void deserializeAttributes(glitch::io::IAttributes *, glitch::io::SAttributeReadWriteOptions *); // slot +0x04 0x3c3a3c
    virtual ~CCoronasSceneNode(); // slot +0x08 0x3c3c24
    virtual bool onRegisterSceneNode(); // slot +0x10 0x3c3b2a
    virtual void render(void *); // slot +0x1C 0x3c3fc6
    HEADER_INLINE virtual const glitch::core::aabbox3df &getBoundingBox() const; // slot +0x30 0x3c4f50
    HEADER_INLINE virtual glitch::scene::E_SCENE_NODE_TYPE getType() const; // slot +0xBC 0x3c4f46
    virtual void setSize(const glitch::core::dimension2df &); // slot +0xF4 0x3c3974

    CCoronasSceneNode(const glitch::collada::CColladaDatabase &, glitch::video::IVideoDriver *, glitch::collada::SCoronas &, glitch::collada::CRootSceneNode *); // 0x3c3c92
    HEADER_INLINE void setMaterial(glitch::collada::SMaterial &, glitch::video::IVideoDriver *); // 0x2c4ad2
    bool isBlocked(); // 0x3c3aac

    int m_unk_118; // +0x118
    float m_unk_11C; // +0x11C
    float m_unk_120; // +0x120
    int m_unk_124; // +0x124
    int m_unk_128; // +0x128
    bool m_unk_12C; // +0x12C
    glitch::core::dimension2df m_width; // +0x130
    float m_boundingBox; // +0x138
    float m_unk_13C; // +0x13C
    float m_unk_140; // +0x140
    float m_unk_144; // +0x144
    float m_unk_148; // +0x148
    float m_unk_14C; // +0x14C
    boost::intrusive_ptr<glitch::video::CMaterial> m_unk_150; // +0x150
    float m_unk_154; // +0x154
    float m_unk_158; // +0x158
    float m_unk_15C; // +0x15C
    float m_unk_160; // +0x160
    float m_unk_164; // +0x164
    int m_unk_168; // +0x168
    int m_unk_16C; // +0x16C
    int m_unk_170; // +0x170
    unsigned int m_vColor; // +0x174
    float m_unk_178; // +0x178
    float m_unk_17C; // +0x17C
    float m_unk_180; // +0x180
    float m_unk_184; // +0x184
    int m_unk_188; // +0x188
    int m_unk_18C; // +0x18C
    int m_unk_190; // +0x190
    int m_unk_194; // +0x194
    unsigned char m_unk_198; // +0x198
    unsigned char m_unk_199; // +0x199
    unsigned char m_unk_19A; // +0x19A
    unsigned char m_unk_19B; // +0x19B
    float m_unk_19C; // +0x19C
    float m_unk_1A0; // +0x1A0
    float m_unk_1A4; // +0x1A4
    int m_unk_1A8; // +0x1A8
    float m_unk_1AC; // +0x1AC
    int m_unk_1B0; // +0x1B0
    int m_unk_1B4; // +0x1B4
    int m_unk_1B8; // +0x1B8
    unsigned char m_unk_1BC; // +0x1BC
    unsigned char m_unk_1BD; // +0x1BD
    unsigned char m_unk_1BE; // +0x1BE
    unsigned char m_unk_1BF; // +0x1BF
    float m_unk_1C0; // +0x1C0
    float m_unk_1C4; // +0x1C4
    float m_unk_1C8; // +0x1C8
    int m_unk_1CC; // +0x1CC
    int m_unk_1D0; // +0x1D0
    int m_unk_1D4; // +0x1D4
    int m_unk_1D8; // +0x1D8
    int m_unk_1DC; // +0x1DC
    unsigned char m_unk_1E0; // +0x1E0
    unsigned char m_unk_1E1; // +0x1E1
    unsigned char m_unk_1E2; // +0x1E2
    unsigned char m_unk_1E3; // +0x1E3
    boost::intrusive_ptr<glitch::video::CVertexStreams> m_unk_1E4; // +0x1E4
    glitch::collada::CRootSceneNode *m_rootSceneNode; // +0x1E8
};
}}
SIZE_IS(glitch::collada::CCoronasSceneNode, 0x1F4);
AT(glitch::collada::CCoronasSceneNode, m_unk_118, 0x118);
AT(glitch::collada::CCoronasSceneNode, m_unk_194, 0x194);
AT(glitch::collada::CCoronasSceneNode, m_rootSceneNode, 0x1E8);

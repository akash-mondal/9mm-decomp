#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/core/aabbox3d.h"
#include "glitch/video/SColor.h"
#include "glitch/scene/ISceneNode.h"

// size 0x198
struct CCylinderSceneNode : glitch::scene::ISceneNode {
    virtual ~CCylinderSceneNode() throw(); // slot +0x08 0x11d4be
    virtual bool onRegisterSceneNode(); // slot +0x10 0x11d182
    virtual void render(void *); // slot +0x1C 0x11d684
    HEADER_INLINE virtual const glitch::core::aabbox3df &getBoundingBox() const; // slot +0x30 0x11ebc2
    virtual boost::intrusive_ptr<glitch::video::CMaterial> getMaterial(unsigned int) const; // slot +0x84 0x11d00e
    HEADER_INLINE virtual glitch::scene::E_SCENE_NODE_TYPE getType() const; // slot +0xBC 0x11ebb8
    virtual int getMaterialCount(); // slot +0xF4 0x11d004
    HEADER_INLINE virtual void setBoundingBox(const glitch::core::aabbox3df &); // slot +0xF8 0x11ebd0

    CCylinderSceneNode(int); // 0x11d038
    void UpdateVertexBuffer(); // 0x11cfae
    void GenerateCylinderIndices(); // 0x11d902
    void EnableClosed(bool); // 0x11e078
    void SetNoSectorsEnabled(int); // 0x11e0a0
    void SetSectorsFaceType(int); // 0x11e0de
    void SetBottomFaceType(int); // 0x11e106
    void SetTopFaceType(int); // 0x11e12e
    void GenerateCylinderVertices(); // 0x11e156
    void ChangeNoSectors(int); // 0x11e5a4
    void ChangeHeight(float); // 0x11e600
    void ChangeRadius(float); // 0x11e628
    void ChangeOddFacesColor(const glitch::video::SColor &); // 0x11e650
    void ChangeEvenFacesColor(const glitch::video::SColor &); // 0x11e682
    void ChangeBottomColor(const glitch::video::SColor &); // 0x11e6b4
    void ChangeTopColor(const glitch::video::SColor &); // 0x11e6e6
    void Init(); // 0x11e718

    glitch::video::SColor m_unk_118; // +0x118
    glitch::video::SColor m_unk_11C; // +0x11C
    glitch::video::SColor m_unk_120; // +0x120
    glitch::video::SColor m_unk_124; // +0x124
    int m_unk_128; // +0x128
    int m_unk_12C; // +0x12C
    int m_unk_130; // +0x130
    bool m_unk_134; // +0x134
    float m_unk_138; // +0x138
    float m_unk_13C; // +0x13C
    int m_unk_140; // +0x140
    int m_unk_144; // +0x144
    glitch::core::aabbox3df m_boundingBox; // +0x148
    boost::intrusive_ptr<glitch::video::CMaterial> m_unk_160; // +0x160
    boost::intrusive_ptr<glitch::video::CMaterial> m_unk_164; // +0x164
    boost::intrusive_ptr<glitch::video::CVertexStreams> m_unk_168; // +0x168
    boost::intrusive_ptr<glitch::video::IBuffer> m_unk_16C; // +0x16C
    boost::intrusive_ptr<glitch::video::IBuffer> m_unk_170; // +0x170
    boost::intrusive_ptr<glitch::video::IBuffer> m_unk_174; // +0x174
    int m_unk_178; // +0x178
    int m_unk_17C; // +0x17C
    int m_unk_180; // +0x180
    int m_unk_184; // +0x184
    int m_unk_188; // +0x188
    int m_unk_18C; // +0x18C
};
SIZE_IS(CCylinderSceneNode, 0x198);
AT(CCylinderSceneNode, m_unk_118, 0x118);
AT(CCylinderSceneNode, m_unk_144, 0x144);
AT(CCylinderSceneNode, m_unk_18C, 0x18C);

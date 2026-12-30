#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/core/vector3d.h"
#include "glitch/scene/ISceneNode.h"

// size 0x168
struct LensFlareSceneNode : glitch::scene::ISceneNode {
    virtual ~LensFlareSceneNode(); // slot +0x08 0x11f862
    virtual bool onRegisterSceneNode(); // slot +0x10 0x11ed86
    virtual void onAnimate(unsigned int); // slot +0x14 0x11eeaa
    virtual void render(void *); // slot +0x1C 0x11ef46
    virtual const glitch::core::aabbox3df &getBoundingBox() const; // slot +0x30 0x11ecca
    virtual boost::intrusive_ptr<glitch::video::CMaterial> getMaterial(unsigned int) const; // slot +0x84 0x11ecfc
    virtual unsigned int getMaterialCount() const; // slot +0x88 0x11ece4
    HEADER_INLINE virtual glitch::scene::E_SCENE_NODE_TYPE getType() const; // slot +0xBC 0x11f9d8

    LensFlareSceneNode(int); // 0x11f700
    void SetFixed(bool); // 0x11ec7e
    void SetInitialPos(glitch::core::vector3df); // 0x11eca4
    void SetAlpha(unsigned char); // 0x11ed20
    void SetScale(float); // 0x11ee3c
    void AddBillboard(boost::intrusive_ptr<glitch::video::ITexture>, bool, float, float); // 0x11f134

    glitch::core::vector3df m_initialPos; // +0x118
    bool m_unk_124; // +0x124
    float m_unk_128; // +0x128
    int m_unk_12C; // +0x12C
    std::vector<boost::intrusive_ptr<glitch::video::CMaterial> > m_unk_130; // +0x130
    std::vector<glitch::scene::CBillboardSceneNode *> m_unk_13C; // +0x13C
    std::vector<float> m_unk_148; // +0x148
    std::vector<float> m_unk_154; // +0x154
};
SIZE_IS(LensFlareSceneNode, 0x168);
AT(LensFlareSceneNode, m_initialPos, 0x118);
AT(LensFlareSceneNode, m_unk_130, 0x130);
AT(LensFlareSceneNode, m_unk_154, 0x154);

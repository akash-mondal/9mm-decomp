#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/scene/ISceneNode.h"

namespace glitch { namespace scene {
// size 0x144
struct CLightSceneNode : glitch::scene::ISceneNode {
    virtual void serializeAttributes(glitch::io::IAttributes *, glitch::io::SAttributeReadWriteOptions * = 0) const; // slot +0x00 0x33f65c
    virtual void deserializeAttributes(glitch::io::IAttributes *, glitch::io::SAttributeReadWriteOptions * = 0); // slot +0x04 0x33f5fa
    virtual ~CLightSceneNode(); // slot +0x08 0x33fbb6
    virtual bool onRegisterSceneNode(); // slot +0x10 0x33f41c
    virtual void render(void *); // slot +0x1C 0x33f3f4
    virtual const glitch::core::aabbox3df &getBoundingBox() const; // slot +0x30 0x33f6be
    virtual glitch::scene::E_SCENE_NODE_TYPE getType() const; // slot +0xBC 0x33f31c
    virtual glitch::scene::ISceneNode *clone(); // slot +0xC0 0x33f5ce

    CLightSceneNode(glitch::scene::CLightSceneNode &); // 0x33f482
    CLightSceneNode(bool); // 0x33f6ee
    CLightSceneNode(int, const glitch::core::vector3df &, const glitch::video::SColorf &, float); // 0x33f908
    void doLightRecalc(); // 0x33f326

    glitch::video::STransformationSource *m_transformationSource; // +0x118
    boost::intrusive_ptr<glitch::video::CLight> m_unk_11C; // +0x11C
    int m_unk_120; // +0x120
    float m_unk_124; // +0x124
    float m_unk_128; // +0x128
    float m_unk_12C; // +0x12C
    float m_unk_130; // +0x130
    float m_unk_134; // +0x134
    float m_unk_138; // +0x138
};
}}
SIZE_IS(glitch::scene::CLightSceneNode, 0x144);
AT(glitch::scene::CLightSceneNode, m_transformationSource, 0x118);
AT(glitch::scene::CLightSceneNode, m_unk_128, 0x128);
AT(glitch::scene::CLightSceneNode, m_unk_138, 0x138);

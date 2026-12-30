#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/core/CMatrix4.h"
#include "glitch/scene/IDummyTransformationSceneNode.h"

namespace glitch { namespace scene {
// size 0x17C
struct CDummyTransformationSceneNode : glitch::scene::IDummyTransformationSceneNode {
    HEADER_INLINE virtual ~CDummyTransformationSceneNode(); // slot +0x08 0x33ef7c
    HEADER_INLINE virtual void render(void *); // slot +0x1C 0x33ee46
    virtual const glitch::core::aabbox3df &getBoundingBox() const; // slot +0x30 0x33ec26
    HEADER_INLINE virtual glitch::scene::E_SCENE_NODE_TYPE getType() const; // slot +0xBC 0x33ee4c
    virtual glitch::scene::ISceneNode *clone(); // slot +0xC0 0x33ecf2
    virtual glitch::core::matrix4 &getRelativeTransformationMatrix(); // slot +0xF4 0x33ec34
    virtual void setRelativeTransformationMatrix(const glitch::core::matrix4 &); // slot +0xF8 0x33ed9a

    CDummyTransformationSceneNode(int); // 0x33ec42

    glitch::core::matrix4 m_relativeTransformationMatrix; // +0x118
    float m_boundingBox; // +0x15C
    float m_unk_160; // +0x160
    float m_unk_164; // +0x164
    float m_unk_168; // +0x168
    float m_unk_16C; // +0x16C
    float m_unk_170; // +0x170
};
}}
SIZE_IS(glitch::scene::CDummyTransformationSceneNode, 0x17C);
AT(glitch::scene::CDummyTransformationSceneNode, m_relativeTransformationMatrix, 0x118);
AT(glitch::scene::CDummyTransformationSceneNode, m_unk_164, 0x164);
AT(glitch::scene::CDummyTransformationSceneNode, m_unk_170, 0x170);

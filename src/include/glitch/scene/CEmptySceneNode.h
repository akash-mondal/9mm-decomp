#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/core/aabbox3d.h"
#include "glitch/scene/ISceneNode.h"

namespace glitch { namespace scene {
// size 0x138
struct CEmptySceneNode : glitch::scene::ISceneNode {
    HEADER_INLINE virtual ~CEmptySceneNode() HEADER_EMPTY_BODY // slot +0x08 0x2cf98
    virtual void render(void *); // slot +0x1C 0x33f0be
    virtual const glitch::core::aabbox3df &getBoundingBox() const; // slot +0x30 0x33f0c4
    HEADER_INLINE virtual glitch::scene::E_SCENE_NODE_TYPE getType() const; // slot +0xBC 0x2c8da
    virtual glitch::scene::ISceneNode *clone(); // slot +0xC0 0x33f1a4

    CEmptySceneNode(int); // 0x33f0d2

    glitch::core::aabbox3df m_boundingBox; // +0x118
};
}}
SIZE_IS(glitch::scene::CEmptySceneNode, 0x138);
AT(glitch::scene::CEmptySceneNode, m_boundingBox, 0x118);

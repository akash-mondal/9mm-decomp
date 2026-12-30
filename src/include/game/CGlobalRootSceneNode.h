#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/scene/SViewFrustum.h"
#include "glitch/scene/CEmptySceneNode.h"

// size 0x144
struct CGlobalRootSceneNode : glitch::scene::CEmptySceneNode {
    HEADER_INLINE virtual ~CGlobalRootSceneNode() HEADER_EMPTY_BODY // slot +0x08 0x2d0a8
    virtual bool onRegisterSceneNode(); // slot +0x10 0x2c6ea

    CGlobalRootSceneNode(int); // 0x2c7d2

    std::vector<glitch::scene::SViewFrustum> m_unk_130; // +0x130
};
SIZE_IS(CGlobalRootSceneNode, 0x144);

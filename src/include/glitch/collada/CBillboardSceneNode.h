#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/collada/CSceneNode.h"

namespace glitch { namespace collada {
// size 0x148
struct CBillboardSceneNode : glitch::collada::CSceneNode {
    HEADER_INLINE virtual ~CBillboardSceneNode(); // slot +0x08 0x2b642c
    virtual const glitch::core::aabbox3df &getTransformedBoundingBox() const; // slot +0x34 0x2b52b6
    virtual void updateAbsolutePosition(bool); // slot +0xB8 0x2b5578
    virtual void computeBoundingBox(); // slot +0xF4 0x2b5342

    HEADER_INLINE CBillboardSceneNode(const glitch::collada::CColladaDatabase &, glitch::collada::SNode *); // 0x2d4c08
};
}}
SIZE_IS(glitch::collada::CBillboardSceneNode, 0x148);

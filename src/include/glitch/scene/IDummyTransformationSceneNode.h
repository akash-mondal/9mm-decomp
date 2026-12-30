#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/scene/ISceneNode.h"

namespace glitch { namespace scene {
// size about 0x120 (never allocated alone)
struct IDummyTransformationSceneNode : glitch::scene::ISceneNode {
    HEADER_INLINE virtual ~IDummyTransformationSceneNode(); // slot +0x08 0x33eed4
    virtual glitch::scene::ISceneNode *clone() = 0; // slot +0xC0
    virtual glitch::core::matrix4 &getRelativeTransformationMatrix() = 0; // slot +0xF4
    virtual void setRelativeTransformationMatrix(const glitch::core::matrix4 &) = 0; // slot +0xF8

    HEADER_INLINE IDummyTransformationSceneNode(int); // 0x33ee56
};
}}
SIZE_IS(glitch::scene::IDummyTransformationSceneNode, 0x120); // estimated

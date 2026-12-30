#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/scene/IBillboard.h"
#include "glitch/scene/ISceneNode.h"

namespace glitch { namespace scene {
// size about 0x124 (never allocated alone)
struct IBillboardSceneNode : glitch::scene::IBillboard, glitch::scene::ISceneNode {
    HEADER_INLINE virtual ~IBillboardSceneNode(); // slot +0x00 0x33bce0

    HEADER_INLINE IBillboardSceneNode(int, const glitch::core::vector3df &); // 0x33bb66
};
}}
SIZE_IS(glitch::scene::IBillboardSceneNode, 0x124); // estimated

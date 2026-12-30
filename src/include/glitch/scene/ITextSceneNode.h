#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/scene/ISceneNode.h"
#include "glitch/scene/IText.h"

namespace glitch { namespace scene {
// size about 0x124 (never allocated alone)
struct ITextSceneNode : glitch::scene::IText, glitch::scene::ISceneNode {
    HEADER_INLINE virtual ~ITextSceneNode(); // slot +0x00 0x363730

    HEADER_INLINE ITextSceneNode(int, const glitch::core::vector3df &); // 0x3635b6
};
}}
SIZE_IS(glitch::scene::ITextSceneNode, 0x124); // estimated

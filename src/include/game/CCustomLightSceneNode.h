#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/scene/CLightSceneNode.h"

// size 0x144
struct CCustomLightSceneNode : glitch::scene::CLightSceneNode {
    HEADER_INLINE virtual ~CCustomLightSceneNode() HEADER_EMPTY_BODY // slot +0x08 0x11a55c

    CCustomLightSceneNode(int, const glitch::video::SColorf &); // 0x11a3e6
};
SIZE_IS(CCustomLightSceneNode, 0x144);

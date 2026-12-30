#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

// size about 0x4 (never allocated alone)
struct CustomSceneNodeAnimatorFilter {
    virtual ~CustomSceneNodeAnimatorFilter(); // slot +0x00 0x84e44

    int CompileFilter(const std::vector<CContainerFilterNode> &, glitch::collada::ISceneNodeAnimator *); // 0x84cc4
};
SIZE_IS(CustomSceneNodeAnimatorFilter, 0x4); // estimated

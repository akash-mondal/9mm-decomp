#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/IReferenceCounted.h"

namespace glitch { namespace scene {
struct IAnimationEndCallBack : glitch::IReferenceCounted {
    virtual void onAnimationEnd(glitch::scene::CAnimatedMeshSceneNode *) = 0; // slot +0x0C, called by buildFrameNr
};
}}
SIZE_IS(glitch::scene::IAnimationEndCallBack, 0x8); // estimated

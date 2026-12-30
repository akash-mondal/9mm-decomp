#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/scene/ISceneNodeAnimator.h"

namespace glitch { namespace scene {
// size about 0x14 (never allocated alone)
struct ISceneNodeAnimatorCameraMaya : glitch::scene::ISceneNodeAnimator {
    HEADER_INLINE virtual ~ISceneNodeAnimatorCameraMaya(); // slot +0x08 0x3581ce
    virtual float getMoveSpeed() const = 0; // slot +0x54
    virtual void setMoveSpeed(float) = 0; // slot +0x58
    virtual float getRotateSpeed() const = 0; // slot +0x5C
    virtual void setRotateSpeed(float) = 0; // slot +0x60
    virtual float getZoomSpeed() const = 0; // slot +0x64
    virtual void setZoomSpeed(float) = 0; // slot +0x68
};
}}
SIZE_IS(glitch::scene::ISceneNodeAnimatorCameraMaya, 0x14); // estimated

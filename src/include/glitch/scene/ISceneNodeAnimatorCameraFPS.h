#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/scene/ISceneNodeAnimator.h"

namespace glitch { namespace scene {
// size about 0x14 (never allocated alone)
struct ISceneNodeAnimatorCameraFPS : glitch::scene::ISceneNodeAnimator {
    HEADER_INLINE virtual ~ISceneNodeAnimatorCameraFPS() HEADER_EMPTY_BODY // slot +0x08 0x357664
    virtual float getMoveSpeed() const = 0; // slot +0x54
    virtual void setMoveSpeed(float) = 0; // slot +0x58
    virtual float getRotateSpeed() const = 0; // slot +0x5C
    virtual void setRotateSpeed(float) = 0; // slot +0x60
    virtual void setKeyMap(glitch::SKeyMap *, unsigned int) = 0; // slot +0x64
    virtual void setVerticalMovement(bool) = 0; // slot +0x68
};
}}
SIZE_IS(glitch::scene::ISceneNodeAnimatorCameraFPS, 0x14); // estimated

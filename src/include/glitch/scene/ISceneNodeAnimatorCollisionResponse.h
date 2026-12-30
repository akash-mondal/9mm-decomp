#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/scene/ISceneNodeAnimator.h"

namespace glitch { namespace scene {
// size about 0x14 (never allocated alone)
struct ISceneNodeAnimatorCollisionResponse : glitch::scene::ISceneNodeAnimator {
    HEADER_INLINE virtual ~ISceneNodeAnimatorCollisionResponse(); // slot +0x08 0x358bde
    virtual bool isFalling() const = 0; // slot +0x54
    virtual void setEllipsoidRadius(const glitch::core::vector3df &) = 0; // slot +0x58
    virtual glitch::core::vector3df getEllipsoidRadius() const = 0; // slot +0x5C
    virtual void setGravity(const glitch::core::vector3df &) = 0; // slot +0x60
    virtual glitch::core::vector3df getGravity() const = 0; // slot +0x64
    virtual void setEllipsoidTranslation(const glitch::core::vector3df &) = 0; // slot +0x68
    virtual glitch::core::vector3df getEllipsoidTranslation() const = 0; // slot +0x6C
    virtual void setWorld(glitch::scene::ITriangleSelector *) = 0; // slot +0x70
    virtual glitch::scene::ITriangleSelector *getWorld() const = 0; // slot +0x74
};
}}
SIZE_IS(glitch::scene::ISceneNodeAnimatorCollisionResponse, 0x14); // estimated

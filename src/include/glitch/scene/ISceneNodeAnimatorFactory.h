#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/IReferenceCounted.h"

namespace glitch { namespace scene {
// size about 0x8 (never allocated alone)
struct ISceneNodeAnimatorFactory : glitch::IReferenceCounted {
    virtual ~ISceneNodeAnimatorFactory() {} // slot +0x00
    virtual glitch::scene::ISceneNodeAnimator *createSceneNodeAnimator(glitch::scene::E_SCENE_NODE_ANIMATOR_TYPE, glitch::scene::ISceneNode *) = 0; // slot +0x0C
    virtual glitch::scene::ISceneNodeAnimator *createSceneNodeAnimator(const char *, glitch::scene::ISceneNode *) = 0; // slot +0x10
    virtual unsigned int getCreatableSceneNodeAnimatorTypeCount() const = 0; // slot +0x14
    virtual glitch::scene::E_SCENE_NODE_ANIMATOR_TYPE getCreateableSceneNodeAnimatorType(unsigned int) const = 0; // slot +0x18
    virtual const char *getCreateableSceneNodeAnimatorTypeName(unsigned int) const = 0; // slot +0x1C
    virtual const char *getCreateableSceneNodeAnimatorTypeName(glitch::scene::E_SCENE_NODE_ANIMATOR_TYPE) const = 0; // slot +0x20
};
}}
SIZE_IS(glitch::scene::ISceneNodeAnimatorFactory, 0x8); // estimated

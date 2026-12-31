#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/IReferenceCounted.h"

namespace glitch { namespace scene {
// size about 0x8 (never allocated alone)
struct ISceneNodeFactory : glitch::IReferenceCounted {
    virtual ~ISceneNodeFactory() {} // slot +0x00, only inlined in the original
    virtual glitch::scene::ISceneNode *addSceneNode(glitch::scene::E_SCENE_NODE_TYPE, glitch::scene::ISceneNode * = 0) = 0; // slot +0x0C
    virtual glitch::scene::ISceneNode *addSceneNode(const char *, glitch::scene::ISceneNode * = 0) = 0; // slot +0x10
    virtual unsigned int getCreatableSceneNodeTypeCount() const = 0; // slot +0x14
    virtual glitch::scene::E_SCENE_NODE_TYPE getCreateableSceneNodeType(unsigned int) const = 0; // slot +0x18
    virtual const char *getCreateableSceneNodeTypeName(unsigned int) const = 0; // slot +0x1C
    virtual const char *getCreateableSceneNodeTypeName(glitch::scene::E_SCENE_NODE_TYPE) const = 0; // slot +0x20
};
}}
SIZE_IS(glitch::scene::ISceneNodeFactory, 0x8); // estimated

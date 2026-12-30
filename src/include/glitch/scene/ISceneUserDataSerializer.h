#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

namespace glitch { namespace scene {
// size about 0x4 (never allocated alone)
struct ISceneUserDataSerializer {
    virtual ~ISceneUserDataSerializer() {} // slot +0x00
    virtual void onCreateNode(glitch::scene::ISceneNode *) = 0; // slot +0x08
    virtual void onReadUserData(glitch::scene::ISceneNode *, glitch::io::IAttributes *) = 0; // slot +0x0C
    virtual glitch::io::IAttributes *createUserData(const glitch::scene::ISceneNode *) = 0; // slot +0x10
};
}}
SIZE_IS(glitch::scene::ISceneUserDataSerializer, 0x4); // estimated

#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/IReferenceCounted.h"
#include "glitch/core/line3d.h"
#include "glitch/core/aabbox3d.h"
#include "glitch/core/position2d.h"
#include "glitch/core/vector3d.h"

namespace glitch { namespace scene {
// size 0x8 (never allocated alone)
struct ISceneCollisionManager : glitch::IReferenceCounted {
    virtual ~ISceneCollisionManager() {} // slot +0x00
    virtual bool getCollisionPoint(const glitch::core::line3df &, glitch::scene::ITriangleSelector *, glitch::core::vector3df &, glitch::core::triangle3df &) = 0; // slot +0x0C
    virtual glitch::core::vector3df getCollisionResultPosition(glitch::scene::ITriangleSelector *, const glitch::core::vector3df &, const glitch::core::vector3df &, const glitch::core::vector3df &, glitch::core::triangle3df &, bool &, float = 0.0005f, const glitch::core::vector3df & = core::vector3df(0.0f, 0.0f, 0.0f)) = 0; // slot +0x10
    virtual glitch::core::line3df getRayFromScreenCoordinates(glitch::core::position2d<int>, glitch::scene::ICameraSceneNode * = 0) = 0; // slot +0x14
    virtual glitch::core::position2d<int> getScreenCoordinatesFrom3DPosition(const glitch::core::vector3df &, glitch::scene::ICameraSceneNode * = 0) = 0; // slot +0x18
    virtual glitch::scene::ISceneNode *getSceneNodeFromScreenCoordinatesBB(glitch::core::position2d<int>, int = 0, bool = false) = 0; // slot +0x1C
    virtual glitch::scene::ISceneNode *getSceneNodeFromRayBB(glitch::core::line3df, int, bool, glitch::scene::ISceneNode *) = 0; // slot +0x20
    virtual glitch::scene::ISceneNode *getSceneNodeFromCameraBB(glitch::scene::ICameraSceneNode *, int = 0, bool = false) = 0; // slot +0x24
};
}}
SIZE_IS(glitch::scene::ISceneCollisionManager, 0x8); // estimated

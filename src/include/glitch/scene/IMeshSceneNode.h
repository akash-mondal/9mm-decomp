#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/scene/ISceneNode.h"

namespace glitch { namespace scene {
// size about 0x120 (never allocated alone)
struct IMeshSceneNode : glitch::scene::ISceneNode {
    HEADER_INLINE virtual ~IMeshSceneNode(); // slot +0x08 0x33acaa
    virtual void setNodeHierarchyAsShadowCaster(bool); // slot +0xE4 0x36383e
    virtual void setMesh(const boost::intrusive_ptr<glitch::scene::IMesh> &) = 0; // slot +0xF4
    virtual boost::intrusive_ptr<glitch::scene::IMesh> getMesh() const = 0; // slot +0xF8

    HEADER_INLINE IMeshSceneNode(int, const glitch::core::vector3df &, const glitch::core::quaternion &, const glitch::core::vector3df &); // 0x33aa70
};
}}
SIZE_IS(glitch::scene::IMeshSceneNode, 0x120); // estimated

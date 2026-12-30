#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/core/aabbox3d.h"
#include "glitch/scene/IMesh.h"

namespace glitch { namespace scene {
// size about 0x20 (never allocated alone)
struct IAnimatedMesh : glitch::scene::IMesh {
    HEADER_INLINE virtual ~IAnimatedMesh() HEADER_EMPTY_BODY // slot +0x00 0x3416c4
    virtual unsigned int getFrameCount() const = 0; // slot +0x30
    virtual boost::intrusive_ptr<glitch::scene::IMesh> getMesh(int, int = 255, int = -1, int = -1) = 0; // slot +0x34
    HEADER_INLINE virtual glitch::scene::E_ANIMATED_MESH_TYPE getMeshType() const; // slot +0x38 0x3413fa

    glitch::core::aabbox3df m_boundingBox; // +0x8
};
}}
SIZE_IS(glitch::scene::IAnimatedMesh, 0x20); // estimated
AT(glitch::scene::IAnimatedMesh, m_boundingBox, 0x8);

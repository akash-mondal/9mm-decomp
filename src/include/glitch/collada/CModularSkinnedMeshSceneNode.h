#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/collada/CSkinnedMeshSceneNode.h"

namespace glitch { namespace collada {
// size 0x16C
struct CModularSkinnedMeshSceneNode : glitch::collada::CSkinnedMeshSceneNode {
    virtual void serializeAttributes(glitch::io::IAttributes *, glitch::io::SAttributeReadWriteOptions *) const; // slot +0x00 0x2dbf22
    virtual void deserializeAttributes(glitch::io::IAttributes *, glitch::io::SAttributeReadWriteOptions *); // slot +0x04 0x2dc062
    HEADER_INLINE virtual ~CModularSkinnedMeshSceneNode() HEADER_EMPTY_BODY // slot +0x08 0x2dc408
    virtual glitch::scene::E_SCENE_NODE_TYPE getType() const; // slot +0xBC 0x2dbe98

    CModularSkinnedMeshSceneNode(const boost::intrusive_ptr<glitch::collada::IMesh> &, glitch::collada::SNode *, int, const glitch::core::vector3df &, const glitch::core::quaternion &, const glitch::core::vector3df &); // 0x2dbea2
};
}}
SIZE_IS(glitch::collada::CModularSkinnedMeshSceneNode, 0x16C);

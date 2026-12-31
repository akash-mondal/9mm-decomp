#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/collada/CMeshSceneNode.h"

namespace glitch { namespace collada {
// size 0x16C
struct CSkinnedMeshSceneNode : glitch::collada::CMeshSceneNode {
    HEADER_INLINE virtual void serializeAttributes(glitch::io::IAttributes *, glitch::io::SAttributeReadWriteOptions *) const; // slot +0x00 0x2dc0fc
    HEADER_INLINE virtual void deserializeAttributes(glitch::io::IAttributes *, glitch::io::SAttributeReadWriteOptions *); // slot +0x04 0x2dc106
    HEADER_INLINE virtual ~CSkinnedMeshSceneNode(); // slot +0x08 0x2dc360
    virtual const glitch::core::aabbox3df &getTransformedBoundingBox() const; // slot +0x34 0x2f0022
    HEADER_INLINE virtual const glitch::core::matrix4 &getAbsoluteTransformation() const; // slot +0x38 0x2dc28e
    virtual glitch::scene::E_SCENE_NODE_TYPE getType() const; // slot +0xBC 0x2f0018

    CSkinnedMeshSceneNode(const boost::intrusive_ptr<glitch::collada::IMesh> &, glitch::collada::SNode *, int, const glitch::core::vector3df &, const glitch::core::quaternion &, const glitch::core::vector3df &); // 0x2f0030

    mutable glitch::core::matrix4 m_unk_120; // +0x120, transformation of the skinned mesh
};
}}
SIZE_IS(glitch::collada::CSkinnedMeshSceneNode, 0x16C);

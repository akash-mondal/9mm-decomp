// Dungeon Hunter 2 reconstruction: github.com/AdamCelermajer/DH_sc
#include "glitch/collada/CSkinnedMeshSceneNode.h"
#include "glitch/collada/ISkinnedMesh.h"
#include "glitch/io/IAttributes.h"
#include "glitch/io/SAttributeReadWriteOptions.h"
#include "glitch/scene/ISceneNode.h"
#include "glitch/ps/PSHalf.h"
#include "functions.h"
#include "globals.h"

namespace glitch { namespace collada {

CSkinnedMeshSceneNode::CSkinnedMeshSceneNode(const boost::intrusive_ptr<IMesh> &mesh, SNode *node, int id, const core::vector3df &position, const core::quaternion &rotation, const core::vector3df &scale)
    : CMeshSceneNode(mesh, node, id, position, rotation, scale)
{
    setAutomaticCulling(scene::E_CULLING_TYPE(2));
}

const core::aabbox3df &CSkinnedMeshSceneNode::getTransformedBoundingBox() const
{
    return getBoundingBox();
}

scene::E_SCENE_NODE_TYPE CSkinnedMeshSceneNode::getType() const
{
    return static_cast<scene::E_SCENE_NODE_TYPE>(0x73656164);
}

}}

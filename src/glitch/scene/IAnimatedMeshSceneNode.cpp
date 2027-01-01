#include "glitch/scene/IAnimatedMeshSceneNode.h"

glitch::scene::IAnimatedMeshSceneNode::~IAnimatedMeshSceneNode()
{
}

glitch::scene::IAnimatedMeshSceneNode::IAnimatedMeshSceneNode(int id, const glitch::core::vector3df &position, const glitch::core::quaternion &rotation, const glitch::core::vector3df &scale)
    : ISceneNode(id, position, rotation, scale)
{
}

#include "glitch/scene/ITextSceneNode.h"

glitch::scene::ITextSceneNode::~ITextSceneNode()
{
}

glitch::scene::ITextSceneNode::ITextSceneNode(int id, const glitch::core::vector3df &position)
    : ISceneNode(id, position)
{
}

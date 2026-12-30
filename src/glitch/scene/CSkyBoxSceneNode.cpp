#include "glitch/scene/CSkyBoxSceneNode.h"
#include "functions.h"
#include "globals.h"
#include "glitch/core/aabbox3d.h"

unsigned int glitch::scene::CSkyBoxSceneNode::getMaterialCount() const
{
    return 6;
}

glitch::scene::E_SCENE_NODE_TYPE glitch::scene::CSkyBoxSceneNode::getType() const
{
    return static_cast<glitch::scene::E_SCENE_NODE_TYPE>(0x5f796b73);
}

const glitch::core::aabbox3df &glitch::scene::CSkyBoxSceneNode::getBoundingBox() const
{
    return *reinterpret_cast<const glitch::core::aabbox3d<float> *>(&m_boundingBox);
}

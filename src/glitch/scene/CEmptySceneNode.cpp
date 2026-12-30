#include "glitch/scene/CEmptySceneNode.h"
#include "functions.h"
#include "globals.h"

glitch::scene::E_SCENE_NODE_TYPE glitch::scene::CEmptySceneNode::getType() const
{
    return static_cast<glitch::scene::E_SCENE_NODE_TYPE>(0x79746d65);
}

const glitch::core::aabbox3df &glitch::scene::CEmptySceneNode::getBoundingBox() const
{
    return *&m_boundingBox;
}

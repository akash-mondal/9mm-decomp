#include "glitch/scene/CSkyBoxSceneNode.h"
#include "functions.h"
#include "globals.h"

unsigned int glitch::scene::CSkyBoxSceneNode::getMaterialCount() const
{
    return 6;
}

glitch::scene::E_SCENE_NODE_TYPE glitch::scene::CSkyBoxSceneNode::getType() const
{
    return static_cast<glitch::scene::E_SCENE_NODE_TYPE>(0x5f796b73);
}

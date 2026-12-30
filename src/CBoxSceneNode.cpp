#include "game/CBoxSceneNode.h"
#include "functions.h"
#include "globals.h"

glitch::scene::E_SCENE_NODE_TYPE CBoxSceneNode::getType() const
{
    return static_cast<glitch::scene::E_SCENE_NODE_TYPE>(0x7862766e);
}

int CBoxSceneNode::getMaterialCount()
{
    return 2;
}

#include "glitch/scene/CTerrainSceneNode.h"
#include "functions.h"
#include "globals.h"

glitch::scene::E_SCENE_NODE_TYPE glitch::scene::CTerrainSceneNode::getType() const
{
    return static_cast<glitch::scene::E_SCENE_NODE_TYPE>(0x72726574);
}

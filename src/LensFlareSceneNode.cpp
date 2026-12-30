#include "game/LensFlareSceneNode.h"
#include "functions.h"
#include "globals.h"

glitch::scene::E_SCENE_NODE_TYPE LensFlareSceneNode::getType() const
{
    return static_cast<glitch::scene::E_SCENE_NODE_TYPE>(0x666c766e);
}

unsigned int LensFlareSceneNode::getMaterialCount() const
{
    return (reinterpret_cast<int>(&*m_unk_130.end()) - reinterpret_cast<int>(&*m_unk_130.begin())) >> 2;
}

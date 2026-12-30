#include "glitch/ps/PSConstants.h"
#include "game/CCustomLightSceneNode.h"
#include "glitch/video/SColorf.h"

DEFINED_IN_HEADER(CCustomLightSceneNode::~CCustomLightSceneNode() {})



// place unknown
CCustomLightSceneNode::CCustomLightSceneNode(int id, const glitch::video::SColorf &color)
    : CLightSceneNode(id, glitch::core::vector3df(0.0f, 0.0f, 0.0f), color, 0.0f)
{
}

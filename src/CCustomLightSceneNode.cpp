#include "game/CCustomLightSceneNode.h"
#include "glitch/video/SColorf.h"

extern "C" void __cxa_pure_virtual()
{
}

CCustomLightSceneNode::CCustomLightSceneNode(int id, const glitch::video::SColorf &color)
    : CLightSceneNode(id, glitch::core::vector3df(0.0f, 0.0f, 0.0f), color, 0.0f)
{
}

inline CCustomLightSceneNode::~CCustomLightSceneNode()
{
}

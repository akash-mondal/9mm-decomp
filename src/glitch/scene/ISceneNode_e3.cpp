#include "glitch/scene/ISceneNode.h"
#include "functions.h"
#include "globals.h"

void glitch::scene::ISceneNode::resetTransform(bool enabled)
{
}

glitch::scene::ISceneNode *glitch::scene::ISceneNode::getParent() const
{
    return m_parent;
}

void glitch::scene::ISceneNode::setGameData(void *value)
{
    m_gameData = value;
}

void glitch::scene::ISceneNode::setRenderingLayer(int value)
{
    m_renderingLayer = value;
}

float glitch::scene::ISceneNode::getCameraOffset() const
{
    return m_cameraOffset;
}

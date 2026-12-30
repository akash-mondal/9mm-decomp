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

const char *glitch::scene::ISceneNode::getName() const
{
    return const_cast<char *>(m_name.c_str());
}

void glitch::scene::ISceneNode::onMaterialChanged()
{
}

int glitch::scene::ISceneNode::getRenderingLayer() const
{
    return m_renderingLayer;
}

void glitch::scene::ISceneNode::setCameraOffset(float value)
{
    m_cameraOffset = value;
}

void *glitch::scene::ISceneNode::getGameData() const
{
    return m_gameData;
}

glitch::scene::ISceneNode *glitch::scene::ISceneNode::clone()
{
    return 0;
}

glitch::scene::E_SCENE_NODE_TYPE glitch::scene::ISceneNode::getType() const
{
    return static_cast<glitch::scene::E_SCENE_NODE_TYPE>(0x6e6b6e75);
}

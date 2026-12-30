#include "glitch/scene/CCameraSceneNode.h"
#include "functions.h"
#include "globals.h"

float glitch::scene::CCameraSceneNode::getNearValue() const
{
    return m_nearValue;
}

void glitch::scene::CCameraSceneNode::setInputReceiverEnabled(bool value)
{
    m_isInputReceiverEnabled = value;
}

float glitch::scene::CCameraSceneNode::getAspectRatio() const
{
    return m_aspectRatio;
}

bool glitch::scene::CCameraSceneNode::getFarToInifinity()
{
    return m_farToInifinity;
}

float glitch::scene::CCameraSceneNode::getFarValue() const
{
    return m_farValue;
}

const glitch::core::vector3df &glitch::scene::CCameraSceneNode::getTarget() const
{
    return *&m_target;
}

const glitch::core::vector3df &glitch::scene::CCameraSceneNode::getUpVector() const
{
    return *&m_upVector;
}

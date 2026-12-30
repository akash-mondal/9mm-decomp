#include "glitch/scene/CCameraSceneNode.h"
#include "functions.h"
#include "globals.h"
#include "glitch/core/CMatrix4.h"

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

float glitch::scene::CCameraSceneNode::getFOV() const
{
    return m_fov;
}

const glitch::core::matrix4 &glitch::scene::CCameraSceneNode::getViewMatrix() const
{
    return *reinterpret_cast<const glitch::core::CMatrix4<float> *>(&m_viewFrustum.m_unk_84);
}

const glitch::core::matrix4 &glitch::scene::CCameraSceneNode::getProjectionMatrix() const
{
    return *reinterpret_cast<const glitch::core::CMatrix4<float> *>(&m_viewFrustum.m_unk_10C);
}

bool glitch::scene::CCameraSceneNode::isInputReceiverEnabled() const
{
    return m_isInputReceiverEnabled;
}

glitch::scene::E_SCENE_NODE_TYPE glitch::scene::CCameraSceneNode::getType() const
{
    return static_cast<glitch::scene::E_SCENE_NODE_TYPE>(0x5f6d6163);
}

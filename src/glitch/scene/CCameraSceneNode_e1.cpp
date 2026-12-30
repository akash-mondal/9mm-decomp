#include "glitch/scene/CCameraSceneNode.h"
#include "functions.h"
#include "globals.h"
#include "glitch/core/CMatrix4.h"

glitch::scene::E_SCENE_NODE_TYPE glitch::scene::CCameraSceneNode::getType() const
{
    return static_cast<glitch::scene::E_SCENE_NODE_TYPE>(0x5f6d6163);
}

const glitch::core::matrix4 &glitch::scene::CCameraSceneNode::getProjectionMatrix() const
{
    return *reinterpret_cast<const glitch::core::CMatrix4<float> *>(&m_viewFrustum.m_unk_10C);
}

const glitch::core::matrix4 &glitch::scene::CCameraSceneNode::getViewMatrix() const
{
    return *reinterpret_cast<const glitch::core::CMatrix4<float> *>(&m_viewFrustum.m_unk_84);
}

bool glitch::scene::CCameraSceneNode::getFarToInifinity()
{
    return m_farToInifinity;
}

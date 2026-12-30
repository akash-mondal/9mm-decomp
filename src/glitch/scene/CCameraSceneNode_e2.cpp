#include "glitch/scene/CCameraSceneNode.h"
#include "glitch/core/aabbox3d.h"
#include "glitch/scene/SViewFrustum.h"
#include "functions.h"
#include "globals.h"

const glitch::scene::SViewFrustum &glitch::scene::CCameraSceneNode::getViewFrustum() const
{
    return m_viewFrustum;
}

const glitch::core::aabbox3df &glitch::scene::CCameraSceneNode::getBoundingBox() const
{
    return *reinterpret_cast<const glitch::core::aabbox3d<float> *>(&m_viewFrustum.m_unk_6C);
}

void glitch::scene::CCameraSceneNode::setTarget(const glitch::core::vector3df &value)
{
    m_target.X = value.X;
    m_target.Y = value.Y;
    m_target.Z = value.Z;
}

void glitch::scene::CCameraSceneNode::setFarToInifinity(bool value)
{
    m_farToInifinity = value;
    recalculateProjectionMatrix();
}

void glitch::scene::CCameraSceneNode::setMAG(float value)
{
    m_unk_138 = value;
    recalculateProjectionMatrix();
}

void glitch::scene::CCameraSceneNode::setFOV(float value)
{
    m_fov = value;
    recalculateProjectionMatrix();
}

void glitch::scene::CCameraSceneNode::setAspectRatio(float value)
{
    m_aspectRatio = value;
    recalculateProjectionMatrix();
}

void glitch::scene::CCameraSceneNode::setFarValue(float value)
{
    m_farValue = value;
    recalculateProjectionMatrix();
}

void glitch::scene::CCameraSceneNode::setNearValue(float value)
{
    m_nearValue = value;
    recalculateProjectionMatrix();
}

void glitch::scene::CCameraSceneNode::setUpVector(const glitch::core::vector3df &value)
{
    m_upVector.X = value.X;
    m_upVector.Y = value.Y;
    m_upVector.Z = value.Z;
}

void glitch::scene::CCameraSceneNode::setProjectionMatrix(const glitch::core::matrix4 &matrix42, bool enabled)
{
    m_isOrthogonal = enabled;
    memcpy(&m_viewFrustum.m_unk_10C, &matrix42, 0x41);
    m_viewFrustum.setTransformState(static_cast<glitch::video::E_TRANSFORMATION_STATE>(2));
}

#include "glitch/scene/CCameraSceneNode.h"
#include "glitch/core/aabbox3d.h"
#include "glitch/scene/SViewFrustum.h"
#include "functions.h"
#include "globals.h"

void glitch::scene::CCameraSceneNode::setMAG(float value)
{
    m_unk_138 = value;
    recalculateProjectionMatrix();
}

void glitch::scene::CCameraSceneNode::setFarToInifinity(bool value)
{
    m_farToInifinity = value;
    recalculateProjectionMatrix();
}

const glitch::core::aabbox3df &glitch::scene::CCameraSceneNode::getBoundingBox() const
{
    return *reinterpret_cast<const glitch::core::aabbox3d<float> *>(&m_viewFrustum.m_unk_6C);
}

const glitch::scene::SViewFrustum &glitch::scene::CCameraSceneNode::getViewFrustum() const
{
    return m_viewFrustum;
}

void glitch::scene::CCameraSceneNode::setProjectionMatrix(const glitch::core::matrix4 &matrix42, bool enabled)
{
    m_isOrthogonal = enabled;
    memcpy(&m_viewFrustum.m_unk_10C, &matrix42, 0x41);
    m_viewFrustum.setTransformState(static_cast<glitch::video::E_TRANSFORMATION_STATE>(2));
}

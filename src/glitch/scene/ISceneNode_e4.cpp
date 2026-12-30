#include "glitch/scene/ISceneNode.h"
#include "functions.h"
#include "globals.h"
#include "glitch/IReferenceCounted.h"
#include "glitch/scene/ITriangleSelector.h"

glitch::core::vector3df glitch::scene::ISceneNode::getAbsolutePosition() const
{
    float amount = m_absoluteTransformation.M[0xe];
    float amount2 = m_absoluteTransformation.M[0xd];
    return glitch::core::vector3df(m_absoluteTransformation.M[0xc], amount2, amount);
}

void glitch::scene::ISceneNode::setTriangleSelector(glitch::scene::ITriangleSelector *value)
{
    if (m_triangleSelector) {
        reinterpret_cast<glitch::IReferenceCounted *>(m_triangleSelector)->drop();
    }
    m_triangleSelector = value;
    if (value) {
        value->m_unk_4 = value->m_unk_4 + 1;
    }
}

void glitch::scene::ISceneNode::setScale(const glitch::core::vector3df &value)
{
    m_scale.X = value.X;
    m_scale.Y = value.Y;
    m_scale.Z = value.Z;
    m_unk_108 = m_unk_108 | 2;
}

void glitch::scene::ISceneNode::setPosition(const glitch::core::vector3df &value)
{
    m_position.X = value.X;
    m_position.Y = value.Y;
    m_position.Z = value.Z;
    m_unk_108 = m_unk_108 | 8;
}

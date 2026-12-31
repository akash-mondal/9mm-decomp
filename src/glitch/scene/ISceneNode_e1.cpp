// inline functions of glitch/scene/ISceneNode.h
#include "glitch/scene/ISceneNode.h"

const glitch::core::matrix4 &glitch::scene::ISceneNode::getAbsoluteTransformation() const
{
    return m_absoluteTransformation;
}

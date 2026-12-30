#include "glitch/scene/CDummyTransformationSceneNode.h"
#include "functions.h"
#include "globals.h"

void glitch::scene::CDummyTransformationSceneNode::render(void *data)
{
}

glitch::core::matrix4 &glitch::scene::CDummyTransformationSceneNode::getRelativeTransformationMatrix()
{
    return *&m_relativeTransformationMatrix;
}

glitch::scene::E_SCENE_NODE_TYPE glitch::scene::CDummyTransformationSceneNode::getType() const
{
    return static_cast<glitch::scene::E_SCENE_NODE_TYPE>(0x796d6d64);
}

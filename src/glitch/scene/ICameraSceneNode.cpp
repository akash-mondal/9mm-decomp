#include "glitch/scene/ICameraSceneNode.h"
#include "glitch/scene/ISceneNode.h"
#include "functions.h"
#include "globals.h"

bool glitch::scene::ICameraSceneNode::isOrthogonal() const
{
    return m_isOrthogonal;
}

bool glitch::scene::ICameraSceneNode::getTargetNode()
{
    return 0;
}

glitch::scene::ISceneNode *glitch::scene::ICameraSceneNode::getTargetNode() const
{
    return 0;
}

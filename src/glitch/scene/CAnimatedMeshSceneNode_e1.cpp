#include "glitch/scene/CAnimatedMeshSceneNode.h"
#include "functions.h"
#include "globals.h"

int glitch::scene::CAnimatedMeshSceneNode::getEndFrame() const
{
    return m_endFrame;
}

float glitch::scene::CAnimatedMeshSceneNode::getFrameNr() const
{
    return m_frameNr;
}

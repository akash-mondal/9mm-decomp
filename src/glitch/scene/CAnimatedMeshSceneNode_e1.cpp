#include "glitch/scene/CAnimatedMeshSceneNode.h"
#include "functions.h"
#include "globals.h"
#include "glitch/IReferenceCounted.h"
#include "glitch/scene/IAnimationEndCallBack.h"
#include "glitch/scene/ISceneNode.h"
#include "glitch/scene/IAnimatedMesh.h"

int glitch::scene::CAnimatedMeshSceneNode::getEndFrame() const
{
    return m_endFrame;
}

float glitch::scene::CAnimatedMeshSceneNode::getFrameNr() const
{
    return m_frameNr;
}

void glitch::scene::CAnimatedMeshSceneNode::setRenderFromIdentity(bool value)
{
    m_renderFromIdentity = value;
}

void glitch::scene::CAnimatedMeshSceneNode::setLoopMode(bool value)
{
    m_looping = value;
}

int glitch::scene::CAnimatedMeshSceneNode::getStartFrame() const
{
    return m_startFrame;
}

void glitch::scene::CAnimatedMeshSceneNode::setAnimationSpeed(float value)
{
    m_framesPerSecond = 0.001f * value;
}

void glitch::scene::CAnimatedMeshSceneNode::onAnimate(unsigned int value)
{
    m_frameNr = buildFrameNr(value);
    glitch::scene::ISceneNode::onAnimate(value);
}

void glitch::scene::CAnimatedMeshSceneNode::setAnimationEndCallback(glitch::scene::IAnimationEndCallBack *value)
{
    if (m_animationEndCallBack) {
        reinterpret_cast<glitch::IReferenceCounted *>(m_animationEndCallBack)->drop();
    }
    m_animationEndCallBack = value;
    if (value) {
        value->m_unk_4 = value->m_unk_4 + 1;
    }
}

unsigned int glitch::scene::CAnimatedMeshSceneNode::getMaterialCount() const
{
    glitch::scene::IAnimatedMesh *animatedMesh = m_unk_118.get();
    if (animatedMesh) {
        return animatedMesh->getMeshBufferCount();
    }
    return 0;
}

#include "glitch/scene/ISceneNodeAnimator.h"
#include "glitch/scene/ITimelineController.h"
#include "glitch/scene/ISceneNode.h"
#include "glitch/SEvent.h"

glitch::scene::ITimelineController *glitch::scene::ISceneNodeAnimator::getTimelineCtrl()
{
    return m_timelineCtrl;
}

bool glitch::scene::ISceneNodeAnimator::isEventReceiverEnabled() const
{
    return 0;
}

void glitch::scene::ISceneNodeAnimator::updateTime(unsigned int value)
{
}

void glitch::scene::ISceneNodeAnimator::setAnimationClip(const char *value)
{
    m_timelineCtrl->setClip(value);
}

void glitch::scene::ISceneNodeAnimator::onUnbind(glitch::scene::ISceneNode *sceneNode)
{
}

int glitch::scene::ISceneNodeAnimator::getLength() const
{
    return 0;
}

glitch::scene::ITimelineController *glitch::scene::ISceneNodeAnimator::getTimelineCtrl() const
{
    return m_timelineCtrl;
}

void glitch::scene::ISceneNodeAnimator::getAnimationClipIndex(const char *text)
{
    m_timelineCtrl->getClipIndex(text);
}

void glitch::scene::ISceneNodeAnimator::setAnimationClip(int value)
{
    m_timelineCtrl->setClip(value);
}

void glitch::scene::ISceneNodeAnimator::onBind(glitch::scene::ISceneNode *sceneNode)
{
}

glitch::scene::E_SCENE_NODE_ANIMATOR_TYPE glitch::scene::ISceneNodeAnimator::getType() const
{
    return static_cast<glitch::scene::E_SCENE_NODE_ANIMATOR_TYPE>(10);
}

bool glitch::scene::ISceneNodeAnimator::onEvent(const glitch::SEvent &event)
{
    return 0;
}

glitch::scene::ISceneNodeAnimator::~ISceneNodeAnimator()
{
    if (m_timelineCtrl) {
        m_timelineCtrl->drop();
    }
}

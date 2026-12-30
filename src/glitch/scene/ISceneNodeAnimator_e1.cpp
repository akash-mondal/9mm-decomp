#include "glitch/scene/ISceneNodeAnimator.h"
#include "glitch/scene/ITimelineController.h"
#include "functions.h"
#include "globals.h"
#include "glitch/scene/ISceneNode.h"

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

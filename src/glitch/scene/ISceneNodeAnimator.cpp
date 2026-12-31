// Dungeon Hunter 2 reconstruction: github.com/AdamCelermajer/DH_sc
#include "glitch/scene/ISceneNodeAnimator.h"
#include "glitch/scene/ITimelineController.h"

namespace glitch { namespace scene {

ISceneNodeAnimator::~ISceneNodeAnimator()
{
    if (m_timelineCtrl)
        m_timelineCtrl->drop();
}

void ISceneNodeAnimator::setTimelineCtrl(ITimelineController *timelineCtrl)
{
    if (m_timelineCtrl)
        m_timelineCtrl->drop();
    m_timelineCtrl = timelineCtrl;
    if (m_timelineCtrl)
        m_timelineCtrl->grab();
}

}}

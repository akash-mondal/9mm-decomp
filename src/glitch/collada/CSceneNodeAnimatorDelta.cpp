#include "glitch/collada/CSceneNodeAnimatorDelta.h"
#include "glitch/collada/CAnimationSet.h"
#include "glitch/collada/CAnimationTrackEx.h"
#include "glitch/collada/CColladaDatabase.h"
#include "glitch/collada/CResFile.h"
#include "glitch/collada/CTimelineController.h"
#include "glitch/collada/SAnimation.h"
#include "glitch/collada/SAnimationAccessor.h"
#include "glitch/collada/SCollada.h"
#include "glitch/collada/animation_track/CApplicatorInfo.h"
#include "functions.h"
#include "globals.h"
#include <iostream>

namespace glitch {
namespace collada {
namespace {

const int BINDING_ANIMATED = 2;

}

void CSceneNodeAnimatorDelta::applyAnimationValues(unsigned int time)
{
    if (!m_animationSet->m_animatedTrackCount && !m_eventsManager) {
        return;
    }
    ISceneNodeAnimator::updateTime(time);
    scene::ITimelineController *timeline = getTimelineCtrl();
    const int position = timeline ? timeline->m_unk_4 : time % m_length;
    const bool isInterpolated = m_unk_C != EIM_STEP;
    const bool isStreamed = m_animationSet->getDatabase(m_currentAnimation)->getCollada()->m_isStreamed != 0;
    SAnimationData *data = reinterpret_cast<SAnimationData *>(getAnimationData(position));
    SAnimationCache cache;
    cache.m_unk_D = isStreamed;
    int i = 0;
    const int count = m_animationSet->m_animatedTrackCount;
    for (; i != count; ++i) {
        void *target = m_unk_28[i];
        std::vector<char, core::SAllocator<char> > buffer;
        buffer.resize(getTargetSize(i));
        void *value = &buffer[0];
        if (target) {
            const CAnimationSet::SBinding &binding = m_animationSet->m_unk_30[m_unk_4C + i];
            if (binding.m_unk_4) {
                m_animationSet->m_unk_18[i]->getIdentityValue(value);
                m_animationSet->m_unk_18[i]->applyValue(value, target, m_unk_34[i]);
            }
            if (binding.m_unk_0 == BINDING_ANIMATED) {
                SAnimationAccessor accessor(reinterpret_cast<SAnimation *>(binding.m_unk_8), data, &cache);
                accessor.applyValue(m_unk_58, position, target, m_unk_34[i], isStreamed ? m_unk_40[0] : m_unk_40[i], isInterpolated);
            }
        }
    }
}


void CSceneNodeAnimatorDelta::computeAnimationValues(unsigned int time)
{
    if (!m_animationSet->m_animatedTrackCount && !m_eventsManager) {
        return;
    }
    ISceneNodeAnimator::updateTime(time);
    scene::ITimelineController *timeline = getTimelineCtrl();
    const int position = timeline ? timeline->m_unk_4 : time % m_length;
    const bool isInterpolated = m_unk_C != EIM_STEP;
    const bool isStreamed = m_animationSet->getDatabase(m_currentAnimation)->getCollada()->m_isStreamed != 0;
    SAnimationData *data = reinterpret_cast<SAnimationData *>(getAnimationData(position));
    SAnimationCache cache;
    cache.m_unk_D = isStreamed;
    for (int i = 0, count = m_animationSet->m_animatedTrackCount; i != count; ++i) {
        void *target = m_unk_28[i];
        if (!target) {
            continue;
        }
        const CAnimationSet::SBinding &binding = m_animationSet->m_unk_30[m_unk_4C + i];
        if (binding.m_unk_4) {
            m_animationSet->m_unk_18[i]->getIdentityValue(target);
        }
        if (binding.m_unk_0 == BINDING_ANIMATED) {
            SAnimationAccessor accessor(reinterpret_cast<SAnimation *>(binding.m_unk_8), data, &cache);
            accessor.getValue(m_unk_58, position, target, isStreamed ? m_unk_40[0] : m_unk_40[i], isInterpolated);
        }
    }
}

CSceneNodeAnimatorDelta::CSceneNodeAnimatorDelta(const boost::intrusive_ptr<CAnimationSet> &animationSet)
    : CSceneNodeAnimatorSet(animationSet), m_unk_58(0)
{
}

}
}

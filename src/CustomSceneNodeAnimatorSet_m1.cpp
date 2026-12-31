#include "game/CustomSceneNodeAnimatorSet.h"
#include "glitch/collada/CAnimationSet.h"
#include "glitch/collada/CAnimationTrackEx.h"
#include "glitch/collada/CColladaDatabase.h"
#include "glitch/collada/CResFile.h"
#include "glitch/collada/CTimelineController.h"
#include "glitch/collada/SAnimationAccessor.h"
#include "glitch/collada/SLibraryAnimationClips.h"
#include "glitch/scene/ITimelineController.h"

namespace {

struct SAccessorState {
    int m_unk_0;
    int m_unk_4;
    bool m_unk_8;
    bool m_unk_9;
};

struct SAnimFileHeader {
    int pad_0[5];
    int m_isSingleKey;
};

struct SAnimFileTable {
    int pad_0[8];
    SAnimFileHeader *m_header;
};

bool DatabaseHasSingleKey(glitch::collada::CColladaDatabase *db)
{
    int *resFile = reinterpret_cast<int *>(db->m_resFile);
    SAnimFileTable *table = reinterpret_cast<SAnimFileTable *>(resFile[4]);
    return table->m_header->m_isSingleKey != 0;
}

}

void CustomSceneNodeAnimatorSet::computeAnimationValues(unsigned int timeMs)
{
    glitch::collada::ISceneNodeAnimator::updateTime(timeMs);

    glitch::scene::ITimelineController *timeline = getTimelineCtrl();
    unsigned int animTime = timeline
        ? static_cast<unsigned int>(timeline->m_unk_4)
        : (timeMs % static_cast<unsigned int>(m_length));

    bool useLoop = (glitch::collada::ISceneNodeAnimator::m_unk_C != 1);
    glitch::collada::CColladaDatabase *db =
        m_animationSet->getDatabase(m_currentAnimation);
    bool singleKey = DatabaseHasSingleKey(db);
    int animData = getAnimationData(static_cast<int>(animTime));

    glitch::collada::SAnimationAccessor accessor;
    SAccessorState state;
    state.m_unk_4 = -1;
    state.m_unk_9 = singleKey;

    int count = m_unk_4 ? CustomSceneNodeAnimatorFilter::m_unk_C : getTargetCount();
    for (int i = 0; i < count; ++i) {
        int trackIndex = m_unk_4 ? m_unk_8[i] : i;
        void *target = m_unk_28[trackIndex];
        if (!target)
            continue;

        glitch::collada::CAnimationSet::SBinding *binding =
            m_animationSet->getBinding(trackIndex + m_unk_4C);

        if (binding->m_unk_4) {
            if (!m_deltaAnimator)
                memcpy(target, reinterpret_cast<const void *>(binding->m_unk_4), static_cast<size_t>(getTargetSize(trackIndex)));
            else
                getAnimationTrackEx(trackIndex)->getIdentityValue(target);
        }

        if (binding->m_unk_0 == 2) {
            accessor.m_unk_0 = reinterpret_cast<const glitch::collada::SAnimation *>(binding->m_unk_8);
            accessor.m_unk_4 = reinterpret_cast<const glitch::collada::SAnimationData *>(animData);
            accessor.m_unk_8 = reinterpret_cast<glitch::collada::SAnimationCache *>(&state);

            if (m_deltaAnimator)
                accessor.getValue(m_unk_DC, static_cast<int>(animTime), target, singleKey ? m_unk_40[0] : m_unk_40[trackIndex], useLoop);
            else
                accessor.getValue(static_cast<int>(animTime), target, singleKey ? m_unk_40[0] : m_unk_40[trackIndex], useLoop);
        }
    }

    updateMotionNode();
    updateRotationNode();
}

void CustomSceneNodeAnimatorSet::applyAnimationValues(unsigned int timeMs)
{
    glitch::collada::ISceneNodeAnimator::updateTime(timeMs);

    glitch::scene::ITimelineController *timeline = getTimelineCtrl();
    unsigned int animTime = timeline
        ? static_cast<unsigned int>(timeline->m_unk_4)
        : (timeMs % static_cast<unsigned int>(m_length));

    bool useLoop = (glitch::collada::ISceneNodeAnimator::m_unk_C != 1);
    glitch::collada::CColladaDatabase *db =
        m_animationSet->getDatabase(m_currentAnimation);
    bool singleKey = DatabaseHasSingleKey(db);
    int animData = getAnimationData(static_cast<int>(animTime));

    SAccessorState state;
    state.m_unk_4 = -1;
    state.m_unk_9 = singleKey;

    int count = m_unk_4 ? CustomSceneNodeAnimatorFilter::m_unk_C : getTargetCount();
    for (int i = 0; i < count; ++i) {
        int trackIndex = m_unk_4 ? m_unk_8[i] : i;
        void *target = m_unk_28[trackIndex];
        if (!target) {
            continue;
        }

        glitch::collada::CAnimationSet::SBinding *binding =
            m_animationSet->getBinding(trackIndex + m_unk_4C);

        if (binding->m_unk_4) {
            if (!m_deltaAnimator) {
                getAnimationTrackEx(trackIndex)->applyValue(
                    reinterpret_cast<void *>(binding->m_unk_4),
                    target,
                    m_unk_34[trackIndex]);
            } else {
                std::vector<char, glitch::core::SAllocator<char> > buffer;
                buffer.resize(static_cast<size_t>(getTargetSize(trackIndex)), 0);
                getAnimationTrackEx(trackIndex)->applyValue(
                    reinterpret_cast<void *>(binding->m_unk_4),
                    &buffer[0],
                    m_unk_34[trackIndex]);
            }
        }

        if (binding->m_unk_0 == 2) {
            glitch::collada::SAnimationAccessor accessor;
            accessor.m_unk_0 = reinterpret_cast<const glitch::collada::SAnimation *>(binding->m_unk_8);
            accessor.m_unk_4 = reinterpret_cast<const glitch::collada::SAnimationData *>(animData);
            accessor.m_unk_8 = reinterpret_cast<glitch::collada::SAnimationCache *>(&state);

            if (!m_deltaAnimator) {
                accessor.applyValue(static_cast<int>(animTime), target,
                                    m_unk_34[trackIndex],
                                    singleKey ? m_unk_40[0] : m_unk_40[trackIndex], useLoop);
            } else {
                accessor.applyValue(m_unk_DC, static_cast<int>(animTime), target,
                                    m_unk_34[trackIndex],
                                    singleKey ? m_unk_40[0] : m_unk_40[trackIndex], useLoop);
            }
        }
    }
}

void CustomSceneNodeAnimatorSet::duplicate(CustomSceneNodeAnimatorSet *other)
{
    m_unk_68 = other->m_unk_68;
    m_motionParam = other->m_motionParam;
    m_unk_70 = other->m_unk_70;
    m_unk_74 = other->m_unk_74;
    m_unk_78 = other->m_unk_78;
    m_unk_7C = other->m_unk_7C;
    m_unk_80 = other->m_unk_80;
    m_unk_84 = other->m_unk_84;
    m_unk_88 = other->m_unk_88;
    m_unk_8C = other->m_unk_8C;
    m_unk_90 = other->m_unk_90;
    m_unk_94.X = other->m_unk_94.X;
    m_unk_94.Y = other->m_unk_94.Y;
    m_unk_94.Z = other->m_unk_94.Z;
    m_unk_A0 = other->m_unk_A0;
    m_unk_A4 = other->m_unk_A4;
    m_unk_A8 = other->m_unk_A8;
    m_unk_AC = other->m_unk_AC;
    m_unk_B0 = other->m_unk_B0;
    m_unk_B4 = other->m_unk_B4;
    m_unk_B8 = other->m_unk_B8;
    m_unk_BC = other->m_unk_BC;
    m_unk_C0 = other->m_unk_C0;
    m_unk_C4 = other->m_unk_C4;
    m_unk_C8 = other->m_unk_C8;
    m_unk_CC = other->m_unk_CC;
    m_unk_D0 = other->m_unk_D0;
    m_unk_D4 = other->m_unk_D4;
    m_deltaAnimator = other->m_deltaAnimator;
    m_unk_DC = other->m_unk_DC;
    m_unk_E0 = other->m_unk_E0;

    if (getCurrentAnimation() != other->getCurrentAnimation()) {
        setCurrentAnimation(other->getCurrentAnimation());
    }

    glitch::collada::CTimelineController *dst =
        static_cast<glitch::collada::CTimelineController *>(m_timelineCtrl);
    glitch::collada::CTimelineController *src =
        static_cast<glitch::collada::CTimelineController *>(other->m_timelineCtrl);

    dst->m_loop = src->m_loop;
    dst->m_unk_1C = src->m_unk_1C;
    dst->m_unk_20 = src->m_unk_20;
    dst->m_unk_24 = src->m_unk_24;
    dst->m_unk_28 = src->m_unk_28;
    dst->m_unk_2C = src->m_unk_2C;
    dst->m_scale = src->m_scale;
    dst->m_currentClipIndex = src->m_currentClipIndex;
    dst->m_unk_3C = src->m_unk_3C;
    dst->m_unk_3D = src->m_unk_3D;
    dst->m_unk_40 = src->m_unk_40;
    dst->m_unk_10 = src->m_unk_10;
    dst->m_unk_14 = src->m_unk_14;
    dst->m_unk_8 = src->m_unk_8;
    dst->m_unk_C = src->m_unk_C;
    *reinterpret_cast<int *>(&dst->m_unk_4) = *reinterpret_cast<int *>(&src->m_unk_4);
}

void CustomSceneNodeAnimatorSet::setAnimation(int animIndex, bool loop, float scale)
{
    m_unk_E0 = animIndex;
    int clipIndex = animIndex;

    for (int i = 0; i < m_animationSet->getAnimationCount(); ++i) {
        const glitch::collada::SLibraryAnimationClips *lib =
            m_animationSet->getDatabase(i)->getAnimationClipLibrary();
        if (clipIndex < lib->m_unk_0) {
            if (getCurrentAnimation() != i) {
                setCurrentAnimation(i);
            }
            break;
        }
        clipIndex -= lib->m_unk_0;
    }

    m_timelineCtrl->setClip(clipIndex);
    m_timelineCtrl->setLoop(loop);
    m_timelineCtrl->setScale(scale);

    if (m_unk_68 >= 0) {
        getAnimationValue(m_unk_68, m_timelineCtrl->getCurrentClipStart(), &m_unk_70);
        getAnimationValue(m_unk_68, m_timelineCtrl->getCurrentClipEnd(), &m_unk_7C);
        m_unk_88 = m_unk_70;
        m_unk_8C = m_unk_74;
        m_unk_90 = m_unk_78;
    }

    if (m_unk_A0 >= 0) {
        getAnimationValue(m_unk_A0, m_timelineCtrl->getCurrentClipStart(), &m_unk_A8);
        getAnimationValue(m_unk_A0, m_timelineCtrl->getCurrentClipEnd(), &m_unk_B4);
        m_unk_C0 = m_unk_A8;
        m_unk_C4 = m_unk_AC;
        m_unk_C8 = m_unk_B0;
    }

    if (m_deltaAnimator) {
        m_unk_DC = m_timelineCtrl->getCurrentClipStart() + 1;
    }
}

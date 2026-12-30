#include "game/CustomSceneNodeAnimatorSet.h"
#include "glitch/collada/CAnimationSet.h"
#include "glitch/collada/CColladaDatabase.h"
#include "glitch/collada/CTimelineController.h"
#include "glitch/collada/SAnimationClip.h"
#include "glitch/collada/SChannel.h"
#include "glitch/collada/SLibraryAnimationClips.h"
#include "glitch/core/vector3d.h"
#include "glitch/scene/ITimelineController.h"

bool CustomSceneNodeAnimatorSet::isTrackEnabled(int)
{
    return true;
}

void CustomSceneNodeAnimatorSet::updateMotionNode()
{
    if (m_unk_68 < 0)
        return;

    float *motion = reinterpret_cast<float *>(m_unk_28[m_unk_68]);
    float deltaZ = motion[2] - m_unk_90;
    float deltaY = motion[1] - m_unk_8C;
    float deltaX = motion[0] - m_unk_88;

    m_unk_94 = deltaX;
    m_unk_98 = deltaY;
    m_unk_9C = deltaZ;
    m_unk_88 = motion[0];
    m_unk_8C = motion[1];
    m_unk_90 = motion[2];

    int frame = m_timelineCtrl->m_unk_4;
    if (frame == 1 || frame == -1)
    {
        float frameValue = static_cast<float>(frame);
        m_unk_94 = (m_unk_7C - m_unk_70) * frameValue + deltaX;
        m_unk_98 = deltaY + (m_unk_80 - m_unk_74) * frameValue;
        m_unk_9C = deltaZ + (m_unk_84 - m_unk_78) * frameValue;
    }

    if ((m_motionParam & 1) == 0)
    {
        motion[0] = motion[0] - m_unk_70;
        m_unk_94 = 0.0f;
    }
    else
    {
        motion[0] = 0.0f;
    }

    if ((m_motionParam & 2) == 0)
    {
        motion[1] = motion[1] - m_unk_74;
        m_unk_98 = 0.0f;
    }
    else
    {
        motion[1] = 0.0f;
    }

    if ((m_motionParam & 4) == 0)
        m_unk_9C = 0.0f;
    else
        motion[2] = m_unk_78;
}

void CustomSceneNodeAnimatorSet::setMotionParam(int motionParam)
{
    m_motionParam = motionParam;
}

void CustomSceneNodeAnimatorSet::updateRotationNode()
{
    if (m_unk_A0 < 0)
        return;

    float *motion = reinterpret_cast<float *>(m_unk_28[m_unk_A0]);
    float deltaZ = motion[2] - m_unk_C8;
    float deltaY = motion[1] - m_unk_C4;
    float deltaX = motion[0] - m_unk_C0;

    m_unk_CC = deltaX;
    m_unk_D0 = deltaY;
    m_unk_D4 = deltaZ;
    m_unk_C0 = motion[0];
    m_unk_C4 = motion[1];
    m_unk_C8 = motion[2];

    int frame = static_cast<glitch::collada::CTimelineController *>(m_timelineCtrl)->m_unk_40;
    if (frame != 0)
    {
        float frameValue = static_cast<float>(frame);
        m_unk_CC = (m_unk_B4 - m_unk_A8) * frameValue + deltaX;
        m_unk_D0 = deltaY + (m_unk_B8 - m_unk_AC) * frameValue;
        m_unk_D4 = deltaZ + (m_unk_BC - m_unk_B0) * frameValue;
    }

    if ((m_unk_A4 & 1) != 0)
        motion[0] = 0.0f;
    if ((m_unk_A4 & 2) != 0)
        motion[1] = 0.0f;
}

void CustomSceneNodeAnimatorSet::setDeltaAnimator(bool deltaAnimator)
{
    m_deltaAnimator = deltaAnimator;
}

glitch::core::vector3df CustomSceneNodeAnimatorSet::getMotionNodeOffset()
{
    glitch::core::vector3df offset;
    offset.X = m_unk_94;
    offset.Y = m_unk_98;
    offset.Z = m_unk_9C;
    return offset;
}

void CustomSceneNodeAnimatorSet::removeBuffers()
{
    m_unk_28.clear();
    m_unk_34.clear();
    m_unk_40.clear();
}

int CustomSceneNodeAnimatorSet::getAnimationId(const char *animationName)
{
    int animationOffset = 0;
    for (int databaseIndex = 0; databaseIndex < m_animationSet->getAnimationCount(); ++databaseIndex)
    {
        glitch::collada::CColladaDatabase *database = m_animationSet->getDatabase(databaseIndex);
        const glitch::collada::SLibraryAnimationClips *library = database->getAnimationClipLibrary();
        for (int clipIndex = 0; clipIndex < library->m_unk_0; ++clipIndex)
        {
            if (strcmp(library->m_unk_4[clipIndex].pad_0, animationName) == 0)
                return animationOffset + clipIndex;
        }
        animationOffset += library->m_unk_0;
    }
    return -1;
}

void CustomSceneNodeAnimatorSet::setAnimation(const char *animationName, bool loop, float value)
{
    int animationId = getAnimationId(animationName);
    if (animationId >= 0)
        setAnimation(animationId, loop, value);
}

void CustomSceneNodeAnimatorSet::syncTo(CustomSceneNodeAnimatorSet *other, int time)
{
    int syncedTime;
    if (other != 0)
    {
        glitch::scene::ITimelineController *otherTimeline = other->getTimelineCtrl();
        glitch::scene::ITimelineController *thisTimeline = m_timelineCtrl;
        int otherTime = otherTimeline->m_unk_4;
        int otherStart = otherTimeline->getCurrentClipStart();
        int otherEnd = otherTimeline->getCurrentClipEnd();
        int otherStartAgain = otherTimeline->getCurrentClipStart();
        int thisStart = thisTimeline->getCurrentClipStart();
        int thisEnd = thisTimeline->getCurrentClipEnd();
        int thisStartAgain = thisTimeline->getCurrentClipStart();
        float ratio = static_cast<float>(otherTime - otherStart) /
                      static_cast<float>(otherEnd - otherStartAgain);
        syncedTime = static_cast<int>(static_cast<float>(thisStart) +
                                      static_cast<float>(thisEnd - thisStartAgain) * ratio);
    }
    else
    {
        syncedTime = m_timelineCtrl->getCurrentClipStart();
    }

    m_timelineCtrl->jumpTo(syncedTime);
    m_timelineCtrl->update(time);
    if (m_unk_68 >= 0)
        getAnimationValue(m_unk_68, m_timelineCtrl->m_unk_4, &m_unk_88);
}

int CustomSceneNodeAnimatorSet::getClipEnd(int animationIndex)
{
    glitch::collada::CAnimationSet *animationSet = m_animationSet.get();
    for (int databaseIndex = 0; databaseIndex < animationSet->getAnimationCount(); ++databaseIndex)
    {
        glitch::collada::CColladaDatabase *database = animationSet->getDatabase(databaseIndex);
        const glitch::collada::SLibraryAnimationClips *library = database->getAnimationClipLibrary();
        if (animationIndex < library->m_unk_0)
        {
            const glitch::collada::SAnimationClip *clips = library->m_unk_4;
            return clips[animationIndex].m_unk_8;
        }
        animationIndex -= library->m_unk_0;
    }
    return -1;
}

int CustomSceneNodeAnimatorSet::getClipStart(int animationIndex)
{
    for (int databaseIndex = 0; databaseIndex < m_animationSet->getAnimationCount(); ++databaseIndex)
    {
        glitch::collada::CColladaDatabase *database = m_animationSet->getDatabase(databaseIndex);
        const glitch::collada::SLibraryAnimationClips *library = database->getAnimationClipLibrary();
        if (animationIndex < library->m_unk_0)
            return library->m_unk_4[animationIndex].m_unk_4;
        animationIndex -= library->m_unk_0;
    }
    return -1;
}

void CustomSceneNodeAnimatorSet::setRotationNode(const char *nodeName)
{
    m_unk_A0 = -1;
    for (int trackIndex = 0;
         trackIndex < static_cast<int>(m_animationSet->getAnimatedTrackCount());
         ++trackIndex)
    {
        const glitch::collada::SChannel *track = m_animationSet->getAnimationTrack(trackIndex);
        if (track->m_unk_8 == 5 && strcmp(track->m_unk_4, nodeName) == 0)
        {
            m_unk_A0 = trackIndex;
            return;
        }
    }
}

void CustomSceneNodeAnimatorSet::setMotionNode(const char *nodeName)
{
    m_unk_68 = -1;
    for (int trackIndex = 0;
         trackIndex < static_cast<int>(m_animationSet->getAnimatedTrackCount());
         ++trackIndex)
    {
        const glitch::collada::SChannel *track = m_animationSet->getAnimationTrack(trackIndex);
        if (track->m_unk_8 == 1 && strcmp(track->m_unk_4, nodeName) == 0)
        {
            m_unk_68 = trackIndex;
            return;
        }
    }
}

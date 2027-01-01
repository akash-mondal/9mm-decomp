#include "glitch/ps/PSConstants.h"
#include "game/CustomSceneNodeAnimatorSet.h"
#include "glitch/collada/CAnimationSet.h"
#include "glitch/collada/CColladaDatabase.h"
#include "glitch/collada/CTimelineController.h"
#include "glitch/collada/SAnimationClip.h"
#include "glitch/collada/SChannel.h"
#include "glitch/collada/SLibraryAnimationClips.h"
#include "glitch/core/vector3d.h"
#include "glitch/scene/ITimelineController.h"

void CustomSceneNodeAnimatorSet::setMotionNode(const char *nodeName)
{
    m_unk_68 = -1;
    for (int trackIndex = 0;
         trackIndex < static_cast<int>(m_animationSet->getAnimatedTrackCount());
         ++trackIndex)
    {
        const glitch::collada::SChannel *track = m_animationSet->getAnimationTrack(trackIndex);
        const bool isWanted = track->m_unk_8 == 1 && strcmp(track->m_unk_4, nodeName) == 0;
        if (isWanted)
        {
            m_unk_68 = trackIndex;
            break;
        }
    }
}

void CustomSceneNodeAnimatorSet::setRotationNode(const char *nodeName)
{
    m_unk_A0 = -1;
    for (int trackIndex = 0;
         trackIndex < static_cast<int>(m_animationSet->getAnimatedTrackCount());
         ++trackIndex)
    {
        const glitch::collada::SChannel *track = m_animationSet->getAnimationTrack(trackIndex);
        const bool isWanted = track->m_unk_8 == 5 && strcmp(track->m_unk_4, nodeName) == 0;
        if (isWanted)
        {
            m_unk_A0 = trackIndex;
            break;
        }
    }
}

int CustomSceneNodeAnimatorSet::getClipStart(int animationIndex)
{
    for (int databaseIndex = 0; databaseIndex < m_animationSet->getAnimationCount(); ++databaseIndex)
    {
        const glitch::collada::SLibraryAnimationClips *library =
            m_animationSet->getDatabase(databaseIndex)->getAnimationClipLibrary();
        if (animationIndex < read_again(library->m_unk_0))
            return library->m_unk_4[animationIndex].m_unk_4;
        animationIndex -= library->m_unk_0;
    }
    return -1;
}

int CustomSceneNodeAnimatorSet::getClipEnd(int animationIndex)
{
    for (int databaseIndex = 0; databaseIndex < m_animationSet->getAnimationCount(); ++databaseIndex)
    {
        const glitch::collada::SLibraryAnimationClips *library =
            m_animationSet->getDatabase(databaseIndex)->getAnimationClipLibrary();
        if (animationIndex < read_again(library->m_unk_0))
            return library->m_unk_4[animationIndex].m_unk_8;
        animationIndex -= library->m_unk_0;
    }
    return -1;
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

void CustomSceneNodeAnimatorSet::setAnimation(const char *animationName, bool loop, float value)
{
    int animationId = getAnimationId(animationName);
    if (animationId >= 0)
        setAnimation(animationId, loop, value);
}

int CustomSceneNodeAnimatorSet::getAnimationId(const char *animationName)
{
    int clipIndex;
    int animationOffset = 0;
    for (int databaseIndex = 0; databaseIndex < m_animationSet->getAnimationCount(); ++databaseIndex)
    {
        const glitch::collada::SLibraryAnimationClips *library =
            m_animationSet->getDatabase(databaseIndex)->getAnimationClipLibrary();
        const int clipCount = read_again(library->m_unk_0);
        clipIndex = 0;
        bool found = false;
        for (; clipIndex < clipCount; ++clipIndex)
        {
            if (strcmp(library->m_unk_4[clipIndex].pad_0, animationName) == 0)
            {
                found = true;
                break;
            }
        }
        if (found) {
            return animationOffset + clipIndex;
        }
        animationOffset += library->m_unk_0;
    }
    return -1;
}


void CustomSceneNodeAnimatorSet::removeBuffers()
{
    m_unk_28.clear();
    m_unk_34.clear();
    m_unk_40.clear();
}

glitch::core::vector3df CustomSceneNodeAnimatorSet::getMotionNodeOffset()
{
    return m_unk_94;
}

void CustomSceneNodeAnimatorSet::setDeltaAnimator(bool deltaAnimator)
{
    m_deltaAnimator = deltaAnimator;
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

    glitch::collada::CTimelineController *timeline =
        static_cast<glitch::collada::CTimelineController *>(m_timelineCtrl);
    if (read_again(timeline->m_unk_40) != 0)
    {
        const float frameValue = static_cast<float>(timeline->m_unk_40);
        const float zStep = (m_unk_BC - m_unk_B0) * frameValue;
        const float yStep = (m_unk_B8 - m_unk_AC) * frameValue;
        const float xStep = (m_unk_B4 - m_unk_A8) * frameValue;
        m_unk_CC = deltaX + xStep;
        m_unk_D0 = deltaY + yStep;
        m_unk_D4 = deltaZ + zStep;
    }

    if ((m_unk_A4 & 1) != 0)
        motion[0] = 0.0f;
    if ((m_unk_A4 & 2) != 0)
        motion[1] = 0.0f;
}

void CustomSceneNodeAnimatorSet::setMotionParam(int motionParam)
{
    m_motionParam = motionParam;
}

void CustomSceneNodeAnimatorSet::updateMotionNode()
{
    if (m_unk_68 < 0)
        return;

    float *motion = reinterpret_cast<float *>(m_unk_28[m_unk_68]);
    float deltaZ = motion[2] - m_unk_90;
    float deltaY = motion[1] - m_unk_8C;
    float deltaX = motion[0] - m_unk_88;

    m_unk_94.X = deltaX;
    m_unk_94.Y = deltaY;
    m_unk_94.Z = deltaZ;
    m_unk_88 = motion[0];
    m_unk_8C = motion[1];
    m_unk_90 = motion[2];

    glitch::collada::CTimelineController *timeline =
        static_cast<glitch::collada::CTimelineController *>(m_timelineCtrl);
    const int frame = timeline->m_unk_40;
    const int absFrame = frame < 0 ? -frame : frame;
    if (frame != 0 && absFrame <= 1)
    {
        float frameValue = static_cast<float>(frame);
        const float zz = deltaZ + (m_unk_84 - m_unk_78) * frameValue;
        const float yy = deltaY + (m_unk_80 - m_unk_74) * frameValue;
        const float xx = deltaX + (m_unk_7C - m_unk_70) * frameValue;
        m_unk_94.X = xx;
        m_unk_94.Y = yy;
        m_unk_94.Z = zz;
    }

    glitch::core::vector3df *mv = reinterpret_cast<glitch::core::vector3df *>(motion);
    if ((m_motionParam & 1) != 0)
    {
        mv->X = 0.0f;
    }
    else
    {
        mv->X -= m_unk_70;
        m_unk_94.X = 0.0f;
    }

    if ((m_motionParam & 2) != 0)
    {
        mv->Y = 0.0f;
    }
    else
    {
        mv->Y -= m_unk_74;
        m_unk_94.Y = 0.0f;
    }

    if ((m_motionParam & 4) != 0)
        mv->Z = m_unk_78;
    else
        m_unk_94.Z = 0.0f;
}

bool CustomSceneNodeAnimatorSet::isTrackEnabled(int)
{
    return true;
}

bool AreNodesNameEqual(char const *a, char const *b)
{
    const int lenA = strlen(a);
    const int lenB = strlen(b);
    if (strcmp(a, b) == 0)
        return true;
    if (lenB + 5 == lenA && strncmp(a, b, lenB) == 0)
        return strncmp(a + lenA - 5, "-node", 5) == 0;
    return false;
}

#include "game/CustomSceneNodeAnimatorMixer.h"
#include "game/CContainerFilterNode.h"

void CustomSceneNodeAnimatorMixer::AddFilter(int layer, const std::vector<CContainerFilterNode> &filters)
{
    if (!(layer >= 0 && (unsigned int)layer < m_unk_28.size())) {
        printf("assert %s failed(%d) %s\n", "layer >= 0 && layer < Animators.size()", 862, "/Developer/Gameloft/9mm/trunk/prj/MacOsx/../../src/Gameplay/Glitch/SceneNodes/CustomSceneNodeAnimator.cpp");
    }
    glitch::collada::ISceneNodeAnimator *animator = m_unk_28[layer];
    for (int i = 0; i < animator->getTargetCount(); ++i) {
        const char *uri = animator->getBindURI(i);
        m_unk_88[i][layer] = 0;
        const int count = filters.size();
        for (int j = 0; j != count; ++j) {
            if (AreNodesNameEqual(uri, filters[j].m_unk_0.c_str())) {
                m_unk_88[i][layer] = filters[j].m_unk_4;
                break;
            }
        }
    }
}

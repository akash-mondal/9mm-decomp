// PlayerAnimationComponent_e2.cpp
#include "game/PlayerAnimationComponent.h"
#include "game/BlendController.h"
#include "game/CustomSceneNodeAnimatorBlender.h"
#include "game/CustomSceneNodeAnimatorMixer.h"
#include "game/CustomSceneNodeAnimatorSet.h"
#include "glitch/collada/CAnimationSet.h"
#include "glitch/collada/SChannel.h"
#include "glitch/scene/ISceneNode.h"
#include "glitch/scene/ITimelineController.h"

void PlayerAnimationComponent::CustomAnim2FinishedCallback(
    glitch::scene::ITimelineController *controller, void *userData)
{
    if (!controller->getLoop())
    {
        PlayerAnimationComponent *component =
            static_cast<PlayerAnimationComponent *>(userData);
        component->m_unk_199 = true;
        component->CustomAnimStop(1, 400);
    }
}

void PlayerAnimationComponent::CustomAnim1FinishedCallback(
    glitch::scene::ITimelineController *controller, void *userData)
{
    if (!controller->getLoop())
    {
        PlayerAnimationComponent *component =
            static_cast<PlayerAnimationComponent *>(userData);
        component->m_unk_198 = true;
        component->CustomAnimStop(0, 400);
    }
}

int PlayerAnimationComponent::GetCommonAnimDuration()
{
    CustomSceneNodeAnimatorSet *animator = m_unk_194 ? m_unk_190 : m_unk_18C;
    return animator->getTimelineCtrl()->getCurrentClipLength();
}

int PlayerAnimationComponent::GetShootingAnimDuration()
{
    return m_unk_78->getTimelineCtrl()->getCurrentClipLength();
}

float PlayerAnimationComponent::GetReloadingAnimDuration()
{
    return (float)m_unk_74->getTimelineCtrl()->getCurrentClipLength();
}

void PlayerAnimationComponent::SetReloadingAnimScale(float scale)
{
    m_unk_74->getTimelineCtrl()->setScale(scale);
}

void PlayerAnimationComponent::SaveSave(CMemoryStream *)
{
}

void PlayerAnimationComponent::SaveLoad(CMemoryStream *)
{
}

void PlayerAnimationComponent::SetCommonAnimMotionParam(int motionParam)
{
    m_unk_18C->setMotionParam(motionParam);
    m_unk_190->setMotionParam(motionParam);
}

void PlayerAnimationComponent::PlayAnimation(int animation, int clipIndex, bool loop, float speed)
{
    ++m_unk_194;
    if (m_unk_194 == 2)
        m_unk_194 = 0;

    m_unk_19C = animation;
    if (m_unk_194)
    {
        m_unk_199 = false;
        m_unk_190->setAnimation(animation, loop, speed);
    }
    else
    {
        m_unk_18C->setAnimation(animation, loop, speed);
        m_unk_198 = false;
    }

    StateAnimStop(clipIndex);
    StateAnimStart(m_unk_194 ? 0x14 : 0x13, 1.0f, clipIndex);
}

void PlayerAnimationComponent::SetRotationNode(const char *name)
{
    if (!m_unk_10)
        return;

    glitch::scene::ISceneNode *node = m_unk_10->getSceneNodeFromUID(name);
    m_unk_144 = node;
    if (!node)
        return;
    if (!m_animationSet)
        return;

    for (int trackIndex = 0;
         trackIndex < static_cast<int>(m_animationSet->getAnimatedTrackCount()); ++trackIndex)
    {
        const glitch::collada::SChannel *track = m_animationSet->getAnimationTrack(trackIndex);
        if (track->m_unk_8 == 5 && strcmp(track->m_unk_4, node->getUID()) == 0)
        {
            m_unk_148 = trackIndex;
            return;
        }
    }
}

void PlayerAnimationComponent::addToFlatTree(CustomSceneNodeAnimatorSet *set, float weight)
{
    CustomSceneNodeAnimatorBlender *blender = m_customSceneNodeAnimatorBlender;
    int bestIndex = 0;
    float bestWeight = 1.0f;
    for (int i = 0; i < 5; ++i)
    {
        float currentWeight = blender->m_unk_34[i];
        if (currentWeight < bestWeight)
        {
            bestIndex = i;
            bestWeight = currentWeight;
        }
    }

    if (bestWeight < weight)
    {
        CustomSceneNodeAnimatorSet *animator =
            static_cast<CustomSceneNodeAnimatorSet *>(blender->m_unk_28[bestIndex]);
        animator->duplicate(set);
        blender->m_unk_34[bestIndex] = weight;
        m_unk_68[bestIndex] = set;
        return;
    }

    blender->m_unk_28[bestIndex]->getTimelineCtrl();
}

void PlayerAnimationComponent::updateFlatTree(glitch::scene::ISceneNodeAnimator *animator,
                                              float weight)
{
    if (animator->getType() == 11)
    {
        addToFlatTree(static_cast<CustomSceneNodeAnimatorSet *>(animator), weight);
        return;
    }
    if (animator->getType() == 12)
    {
        CustomSceneNodeAnimatorBlender *blender =
            static_cast<CustomSceneNodeAnimatorBlender *>(animator);
        for (int i = 0; i < static_cast<int>(blender->m_unk_28.size()); ++i)
        {
            float childWeight = blender->m_unk_34[i];
            if (__builtin_isgreater(childWeight, 0.0f))
                updateFlatTree(blender->m_unk_28[i], childWeight * weight);
        }
    }
}

void PlayerAnimationComponent::SetFreeLookJumpIntensities(float *a1, float *a2, float *a3,
                                                         float *a4, float *a5)
{
    m_unk_7C[21]->m_unk_C[0] = a1;
    m_unk_7C[21]->m_unk_C[1] = a2;
    m_unk_7C[21]->m_unk_C[2] = a3;
    m_unk_7C[21]->m_unk_C[3] = a4;
    m_unk_7C[21]->m_unk_C[4] = a5;
}

#include "game/PlayerAnimationComponent.h"
#include "game/BlendController.h"
#include "game/CustomSceneNodeAnimatorBlender.h"
#include "game/CustomSceneNodeAnimatorMixer.h"
#include "game/CustomSceneNodeAnimatorSet.h"
#include "glitch/collada/CAnimationSet.h"
#include "glitch/collada/SChannel.h"
#include "glitch/scene/ISceneNode.h"

void PlayerAnimationComponent::SetRollIntensities(float *a1, float *a2, float *a3, float *a4)
{
    m_unk_7C[18]->m_unk_C[0] = a1;
    m_unk_7C[18]->m_unk_C[1] = a2;
    m_unk_7C[18]->m_unk_C[2] = a3;
    m_unk_7C[18]->m_unk_C[3] = a4;
}

void PlayerAnimationComponent::SetMoveIntensities(float *a1, float *a2, float *a3,
                                                  float *a4, float *a5, float *a6)
{
    static const int kIndices[] = { 4, 16, 17, 5, 6, 7, 12, 13, 14, 15 };
    for (int i = 0; i < 10; ++i)
    {
        BlendController *blend = m_unk_7C[kIndices[i]];
        blend->m_unk_C[0] = a1;
        blend->m_unk_C[1] = a2;
        blend->m_unk_C[2] = a3;
        blend->m_unk_C[3] = a4;
        blend->m_unk_C[4] = a5;
        blend->m_unk_C[5] = a6;
    }
}

void PlayerAnimationComponent::SetFreeLookJumpAnimations(const char *a1, const char *a2,
                                                         const char *a3, const char *a4,
                                                         const char *a5)
{
    m_unk_1C[m_unk_170]->setAnimation(a1, false, 1.0f);
    m_unk_1C[m_unk_170 + 1]->setAnimation(a2, false, 1.0f);
    m_unk_1C[m_unk_170 + 2]->setAnimation(a3, false, 1.0f);
    m_unk_1C[m_unk_170 + 3]->setAnimation(a4, false, 1.0f);
    m_unk_1C[m_unk_170 + 4]->setAnimation(a5, false, 1.0f);
}

bool PlayerAnimationComponent::IsNotReloading()
{
    return m_unk_7C[25]->m_rootAnimator->m_unk_34[1] < 0.2f;
}

bool PlayerAnimationComponent::IsReadyToShoot()
{
    glitch::collada::CSceneNodeAnimatorBlender *root = m_unk_7C[22]->m_rootAnimator;
    return root->m_unk_34[0] < 0.2f &&
           root->m_unk_34[4] < 0.2f &&
           root->m_unk_34[8] < 0.2f &&
           root->m_unk_34[12] < 0.2f;
}

bool PlayerAnimationComponent::TorsoAnimRunning()
{
    return m_unk_34[0]->m_unk_34[1] > 0.0f;
}

bool PlayerAnimationComponent::HurtAnimRunning()
{
    BlendController *blend = m_unk_7C[24];
    float *weight = blend->m_unk_C[1];
    float value = weight ? *weight : blend->m_unk_18[1];
    return value > 0.0f;
}

bool PlayerAnimationComponent::ShootAnimRunning()
{
    BlendController *blend = m_unk_7C[23];
    float *weight = blend->m_unk_C[1];
    float value = weight ? *weight : blend->m_unk_18[1];
    return value > 0.0f;
}

bool PlayerAnimationComponent::CommonAnimFinished()
{
    int index;
    if (m_unk_194)
    {
        if (m_unk_199)
            return true;
        index = 20;
    }
    else
    {
        if (m_unk_198)
            return true;
        index = 19;
    }
    BlendController *blend = m_unk_7C[22];
    float *weight = blend->m_unk_C[index];
    float value = weight ? *weight : blend->m_unk_18[index];
    return (double)value < 0.1;
}

void PlayerAnimationComponent::RotateHead(float pitch, float yaw)
{
    if (m_gameObject)
        return;
    pitch = pitch < -46.0f ? -46.0f : pitch;
    pitch = pitch < 46.0f ? pitch : 46.0f;
    m_unk_180 = pitch;
    m_unk_184 = yaw;
}

void PlayerAnimationComponent::SetMotionNode(const char *name)
{
    if (!m_unk_10)
        return;
    glitch::scene::ISceneNode *node = m_unk_10->getSceneNodeFromUID(name);
    m_unk_13C = node;
    if (!node)
        return;
    if (!m_animationSet)
        return;
    for (int trackIndex = 0;
         trackIndex < static_cast<int>(m_animationSet->getAnimatedTrackCount());
         ++trackIndex)
    {
        const glitch::collada::SChannel *track = m_animationSet->getAnimationTrack(trackIndex);
        if (track->m_unk_8 == 1 && strcmp(track->m_unk_4, node->getUID()) == 0)
        {
            m_unk_140 = trackIndex;
            return;
        }
    }
}

void PlayerAnimationComponent::SetJumpShootRollTransitionDuration(int duration)
{
    BlendController *blend = m_unk_7C[18];
    for (int i = 0; i < static_cast<int>(blend->m_unk_8); ++i)
        blend->m_unk_24[i] = duration ? 1.0f / (float)duration : -1.0f;
}

void PlayerAnimationComponent::TorsoAnimStart(const char *animationName, bool loop,
                                              float speed, int duration)
{
    m_unk_16F = false;
    m_unk_74->setAnimation(animationName, loop, speed);
    BlendController *blend = m_unk_34[0]->m_blendController;
    blend->m_unk_18[1] = 1.0f;
    blend->m_unk_C[1] = 0;
    blend->m_unk_24[1] = duration ? 1.0f / (float)duration : -1.0f;
}

void PlayerAnimationComponent::ShootAnimStop()
{
    BlendController *blend = m_unk_7C[23];
    blend->m_unk_18[1] = 0.0f;
    blend->m_unk_C[1] = 0;
    blend->m_unk_24[1] = 1.0f / 300.0f;
}

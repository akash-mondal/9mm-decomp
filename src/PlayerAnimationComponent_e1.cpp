#include "game/PlayerAnimationComponent.h"
#include "game/BlendController.h"
#include "game/CustomSceneNodeAnimatorBlender.h"
#include "game/CustomSceneNodeAnimatorMixer.h"
#include "game/CustomSceneNodeAnimatorSet.h"
#include "glitch/scene/ITimelineController.h"

void PlayerAnimationComponent::StateAnimFinishedCallback(glitch::scene::ITimelineController *timeline, void *user)
{
    PlayerAnimationComponent *component = static_cast<PlayerAnimationComponent *>(user);
    if (!timeline->getLoop())
        component->m_unk_16C = true;
}

void PlayerAnimationComponent::ShootAnimFinishedCallback(glitch::scene::ITimelineController *timeline, void *user)
{
    PlayerAnimationComponent *component = static_cast<PlayerAnimationComponent *>(user);
    if (!timeline->getLoop())
    {
        component->m_unk_16D = true;
        component->ShootAnimStop();
    }
}

int PlayerAnimationComponent::GetType() const
{
    return 0x20;
}

void PlayerAnimationComponent::Init()
{
}

void PlayerAnimationComponent::ReInit()
{
}

void PlayerAnimationComponent::SetHeadRotationTarget(CGameObject *target)
{
    m_gameObject = target;
    if (!target)
        m_unk_180 = 0.0f;
}

void PlayerAnimationComponent::StateAnimStart(int index, float weight, int duration)
{
    BlendController *blend = m_unk_7C[22];
    blend->m_unk_18[index] = weight;
    blend->m_unk_C[index] = 0;
    blend->m_unk_24[index] = duration ? 1.0f / (float)duration : -1.0f;
}

float *PlayerAnimationComponent::StateAnimStop(int duration)
{
    BlendController *blend = m_unk_7C[22];
    float speed = duration ? 1.0f / (float)duration : -1.0f;
    for (int i = 0; i < 22; ++i)
    {
        blend->m_unk_18[i] = 0.0f;
        blend->m_unk_C[i] = 0;
        blend->m_unk_24[i] = speed;
    }
    return &blend->m_unk_24[0];
}

bool PlayerAnimationComponent::StateAnimFinished()
{
    return m_unk_16C;
}

void PlayerAnimationComponent::SetShootAnimScale(float scale)
{
    m_unk_78->getTimelineCtrl()->setScale(scale);
}

void PlayerAnimationComponent::TorsoAnimStop(int duration)
{
    BlendController *blend = m_unk_34[0]->m_blendController;
    blend->m_unk_18[1] = 0.0f;
    blend->m_unk_C[1] = 0;
    blend->m_unk_24[1] = duration ? 1.0f / (float)duration : -1.0f;
}

void PlayerAnimationComponent::TorsoAnimFinishedCallback(glitch::scene::ITimelineController *timeline, void *user)
{
    PlayerAnimationComponent *component = static_cast<PlayerAnimationComponent *>(user);
    if (!timeline->getLoop())
    {
        component->m_unk_16F = true;
        component->TorsoAnimStop(200);
    }
}

bool PlayerAnimationComponent::TorsoAnimFinished()
{
    return m_unk_16F;
}

void PlayerAnimationComponent::CustomAnimStop(int which, int duration)
{
    int index = which == 0 ? 19 : 20;
    BlendController *blend = m_unk_7C[22];
    blend->m_unk_18[index] = 0.0f;
    blend->m_unk_C[index] = 0;
    blend->m_unk_24[index] = duration ? 1.0f / (float)duration : -1.0f;
}

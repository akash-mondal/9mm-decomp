#include "game/NPCAnimationComponent.h"
#include "game/BlendController.h"
#include "game/CGameObject.h"
#include "game/CLevel.h"
#include "game/CustomSceneNodeAnimatorSet.h"
#include "glitch/scene/ITimelineController.h"

int NPCAnimationComponent::GetCurrentAnimationLength()
{
    if (m_unk_194 == 0)
        return m_unk_18C->getTimelineCtrl()->getCurrentClipLength();
    return m_unk_190->getTimelineCtrl()->getCurrentClipLength();
}

int NPCAnimationComponent::GetType() const
{
    return 13;
}

const char *NPCAnimationComponent::GetLeftJumpAnim()
{
    return reinterpret_cast<const char *const *>(0x516a00)[m_unk_1A0 * 76];
}

const char *NPCAnimationComponent::GetRightJumpAnim()
{
    return reinterpret_cast<const char *const *>(0x516a04)[m_unk_1A0 * 76];
}

void NPCAnimationComponent::SetCurrentAnimationLoop(bool loop)
{
    if (m_unk_194 == 0)
        m_unk_18C->setAnimation(m_unk_19C, loop, 1.0f);
    else
        m_unk_190->setAnimation(m_unk_19C, loop, 1.0f);
}

bool NPCAnimationComponent::IsCurrentAnimFinished()
{
    if (m_unk_194 == 0)
        return m_unk_198 || m_unk_7C[17]->getWeight(15) < 0.1f;
    return m_unk_199 || m_unk_7C[17]->getWeight(16) < 0.1f;
}

float *NPCAnimationComponent::StateAnimStop(int duration)
{
    m_unk_7C[17]->setWeight(0, 0.0f);
    float *result = m_unk_7C[17]->setTransition(0, duration);

    for (int i = 1; i != 17; ++i) {
        m_unk_7C[17]->setWeight(i, 0.0f);
        result = m_unk_7C[17]->setTransition(i, duration);
    }
    return result;
}

void NPCAnimationComponent::StateAnimStart(int index, float weight,
                                            int duration)
{
    m_unk_7C[17]->setWeight(index, weight);
    m_unk_7C[17]->setTransition(index, duration);
}

void NPCAnimationComponent::PlayAnimation(int animation, int clipIndex,
                                           bool loop, float speed)
{
    ++m_unk_194;
    m_unk_194 = m_unk_194 == 2 ? 0 : m_unk_194;

    m_unk_19C = animation;
    if (m_unk_194 == 0) {
        m_unk_18C->setAnimation(animation, loop, speed);
        m_unk_198 = false;
    } else {
        m_unk_199 = false;
        m_unk_190->setAnimation(animation, loop, speed);
    }

    StateAnimStop(clipIndex);
    StateAnimStart(m_unk_194 ? 16 : 15, 1.0f, clipIndex);
}

void NPCAnimationComponent::CustomAnimStop(int which, int duration)
{
    int index = which ? 16 : 15;
    m_unk_7C[17]->setWeight(index, 0.0f);
    m_unk_7C[17]->setTransition(index, duration);
}

void NPCAnimationComponent::CustomAnim2FinishedCallback(
    glitch::scene::ITimelineController *controller, void *userData)
{
    if (!controller->getLoop()) {
        NPCAnimationComponent *component =
            static_cast<NPCAnimationComponent *>(userData);
        component->m_unk_199 = true;
        component->CustomAnimStop(1, 400);
    }
}

void NPCAnimationComponent::CustomAnim1FinishedCallback(
    glitch::scene::ITimelineController *controller, void *userData)
{
    if (!controller->getLoop()) {
        NPCAnimationComponent *component =
            static_cast<NPCAnimationComponent *>(userData);
        component->m_unk_198 = true;
        component->CustomAnimStop(0, 400);
    }
}

void NPCAnimationComponent::Update(int deltaTime)
{
    ++CLevel::s_iDebugInfoActiveEnemies;

    if (IComponent::m_gameObject->IsDead() && IsCurrentAnimFinished())
        return;

    PlayerAnimationComponent::Update(deltaTime);
}

void NPCAnimationComponent::EnableCurrentAnimationMotionUpdate(bool enabled,
                                                               int motionParam)
{
    if (enabled) {
        m_unk_18C->setMotionParam(motionParam);
        m_unk_190->setMotionParam(motionParam);
    } else {
        m_unk_18C->setMotionParam(0);
        m_unk_190->setMotionParam(0);
    }
}

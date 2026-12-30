#include "game/PlayerAnimationComponent.h"
#include "game/BlendController.h"
#include "game/CComponentPlayerAnimation.h"
#include "game/CContainerFilterNode.h"
#include "game/CustomSceneNodeAnimatorBlender.h"
#include "game/CustomSceneNodeAnimatorSet.h"
#include "glitch/collada/ISceneNodeAnimator.h"
#include "glitch/collada/STriggeredEvent.h"
#include "glitch/scene/ITimelineController.h"

extern const char *STATE_ANIM_NAMES[][72];

void PlayerAnimationComponent::HurtAnimFinishedCallback(glitch::scene::ITimelineController *timeline, void *user)
{
    PlayerAnimationComponent *component = static_cast<PlayerAnimationComponent *>(user);
    if (!timeline->getLoop()) {
        component->m_unk_16E = true;
        BlendController *blend = component->m_unk_7C[24];
        blend->m_unk_18[1] = 0.0f;
        blend->m_unk_C[1] = 0;
    }
}

void PlayerAnimationComponent::CommonAnimStart(const char *animationName, bool loop, float speed, int motionParam)
{
    int animationId = m_unk_18C->getAnimationId(animationName);
    if (animationId >= 0) {
        PlayAnimation(animationId, motionParam, loop, speed);
    }
}

void PlayerAnimationComponent::HurtAnimStart(const char *animationName, bool loop, float speed, float weight)
{
    BlendController *blend = m_unk_7C[24];
    glitch::collada::ISceneNodeAnimator *animator = blend->m_rootAnimator->m_unk_28[1];
    CustomSceneNodeAnimatorSet *set = 0;
    if (animator->getType() == 0xB) {
        set = static_cast<CustomSceneNodeAnimatorSet *>(blend->m_rootAnimator->m_unk_28[1]);
    }
    CustomSceneNodeAnimatorSet *volatile callSet = set;
    callSet->setAnimation(animationName, loop, speed);
    blend = m_unk_7C[24];
    blend->m_unk_18[1] = weight;
    blend->m_unk_C[1] = 0;
}

void PlayerAnimationComponent::ShootAnimStart(const char *animationName, bool loop, float speed, float weight)
{
    BlendController *blend = m_unk_7C[23];
    glitch::collada::ISceneNodeAnimator *animator = blend->m_rootAnimator->m_unk_28[1];
    CustomSceneNodeAnimatorSet *set = 0;
    if (animator->getType() == 0xB) {
        set = static_cast<CustomSceneNodeAnimatorSet *>(blend->m_rootAnimator->m_unk_28[1]);
    }
    CustomSceneNodeAnimatorSet *volatile callSet = set;
    callSet->setAnimation(animationName, loop, speed);
    blend = m_unk_7C[23];
    blend->m_unk_18[1] = weight;
    blend->m_unk_C[1] = 0;
    blend = m_unk_7C[23];
    blend->m_unk_24[1] = -1.0f;
}

void PlayerAnimationComponent::SetCurrentWeaponAnimationGroup(int groupIndex)
{
    m_unk_1A0 = groupIndex;
    for (int i = 0; i < m_unk_174; ++i) {
        m_unk_1C[i]->setAnimation(STATE_ANIM_NAMES[groupIndex][i], i <= m_unk_174 - 5, 1.0f);
    }
    if (groupIndex == 7) {
        m_unk_7C[17]->setSpeed(0.7f);
    }
}

void PlayerAnimationComponent::ResetComponent()
{
    SetCurrentWeaponAnimationGroup(1);
    StateAnimStop(0);
    StateAnimStart(0, 1.0f, 0);
    Update(0);
}

void PlayerAnimationComponent::StateAnimSetSpeed(int index, float speed)
{
    BlendController *blend = m_unk_7C[22];
    glitch::collada::ISceneNodeAnimator *animator = blend->m_rootAnimator->m_unk_28[index];
    CustomSceneNodeAnimatorBlender *blender = 0;
    if (animator->getType() == 0xC) {
        blender = static_cast<CustomSceneNodeAnimatorBlender *>(blend->m_rootAnimator->m_unk_28[index]);
    }
    blender->m_blendController->setSpeed(speed);
}

void PlayerAnimationComponent::AnimationEventCallback(const glitch::collada::STriggeredEvent &event, void *user)
{
    std::vector<std::string> &strings = static_cast<PlayerAnimationComponent *>(user)->m_unk_15C;
    std::string value(event.m_unk_4);
    void (std::vector<std::string>::*volatile pushBack)(const std::string &) =
        &std::vector<std::string>::push_back;
    (strings.*pushBack)(value);
}

PlayerAnimationComponent::PlayerAnimationComponent(CGameObject *gameObject)
    : m_unk_10(0),
      m_animationSet(0),
      m_customSceneNodeAnimatorMixer(0),
      m_unk_13C(0),
      m_unk_140(-1),
      m_unk_150(0.0f),
      m_unk_154(0.0f),
      m_unk_158(0.0f),
      m_unk_168(0),
      m_unk_16C(false),
      m_unk_16D(false),
      m_unk_16E(false),
      m_unk_16F(true),
      m_unk_170(0),
      m_unk_174(0),
      m_unk_178(0),
      m_unk_17C(0.0f),
      m_unk_180(0.0f),
      m_unk_184(1.0f),
      m_gameObject(0),
      m_unk_194(0),
      m_unk_198(false),
      m_unk_199(false),
      m_unk_19C(-1),
      m_unk_1A0(0),
      m_unk_1A4(false),
      m_componentPlayerAnimation(0)
{
    IComponent::m_gameObject = gameObject;
    IComponent::m_unk_8 = 0;
    IComponent::m_unk_C = false;
    IComponent::m_unk_D = true;
}

void PlayerAnimationComponent::Load(CMemoryStream *stream)
{
    if (stream != 0) {
        m_componentPlayerAnimation = new CComponentPlayerAnimation();
        m_componentPlayerAnimation->Load(stream);
    } else {
        m_componentPlayerAnimation = static_cast<CComponentPlayerAnimation *>(m_unk_8);
    }
    if (m_componentPlayerAnimation == 0) {
        printf("assert %s failed(%d) %s\n", "m_pLocalTemplate", 0x56b,
               "/Developer/Gameloft/9mm/trunk/prj/MacOsx/../../src/Gameplay/Core/Components/Player/PlayerAnimationComponent.cpp");
    }
    ConstructAnimators();
}

PlayerAnimationComponent::~PlayerAnimationComponent()
{
}

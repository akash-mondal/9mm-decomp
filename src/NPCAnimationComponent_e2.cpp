#include "game/NPCAnimationComponent.h"
#include "game/BlendController.h"
#include "game/CGameObject.h"
#include "game/CMemoryStream.h"
#include "game/CustomSceneNodeAnimatorBlender.h"
#include "game/CustomSceneNodeAnimatorSet.h"
#include "glitch/scene/ITimelineController.h"

extern int random(int);
extern const char *MOVE_ANIM_NAMES[][76];
extern const char *NPC_HURT_ANIM_NAMES[][2];

void NPCAnimationComponent::ResetComponent()
{
    if (IComponent::m_gameObject->m_unk_EC) {
        StateAnimStop(0);
        StateAnimStart(0, 1.0f, 0);
        updateAnimationTree(100);
    }
}

int NPCAnimationComponent::GetAnimnationIdFromName(const char *animationName)
{
    return m_unk_18C->getAnimationId(animationName);
}

NPCAnimationComponent::~NPCAnimationComponent()
{
}

void NPCAnimationComponent::SetCurrentAnimationSpeed(float speed)
{
    m_unk_7C[m_unk_194 == 0 ? 15 : 16]->setSpeed(speed);
}

void NPCAnimationComponent::StartHurtAnim(int hurtIndex)
{
    int choice = random(2);
    const char *animationName = NPC_HURT_ANIM_NAMES[hurtIndex][choice];

    CustomSceneNodeAnimatorSet *animator = static_cast<CustomSceneNodeAnimatorSet *>(
        m_unk_7C[19]->getSetAnimator(1));
    animator->setAnimation(animationName, false, 1.0f);
    m_unk_7C[19]->setWeight(1, 1.0f);
}

bool NPCAnimationComponent::ShootAnimRunning()
{
    return m_unk_7C[18]->getWeight(1) > 0.0f;
}

void NPCAnimationComponent::SetMoveSpeed(float speed)
{
    static const int kMoveAnimations[] = { 4, 9, 6, 7, 8, 5 };
    for (int i = 0; i < 6; ++i)
        m_unk_7C[kMoveAnimations[i]]->setSpeed(speed);
}

void NPCAnimationComponent::SetMoveIntensities(float *forward, float *backward,
                                               float *left, float *right,
                                               float *forwardLeft,
                                               float *forwardRight)
{
    static const int kMoveAnimations[] = { 4, 9, 6, 7, 8, 13, 10, 11, 12, 5 };
    for (int i = 0; i < 10; ++i) {
        int animation = kMoveAnimations[i];
        m_unk_7C[animation]->setWeight(0, forward);
        m_unk_7C[animation]->setWeight(1, backward);
        m_unk_7C[animation]->setWeight(2, left);
        m_unk_7C[animation]->setWeight(3, right);
        m_unk_7C[animation]->setWeight(4, forwardLeft);
        m_unk_7C[animation]->setWeight(5, forwardRight);
    }
}

void NPCAnimationComponent::ShootAnimStop()
{
    m_unk_7C[18]->setWeight(1, 0.0f);
}

void NPCAnimationComponent::ShootAnimStart(const char *animationName, bool loop,
                                           float speed, float weight)
{
    CustomSceneNodeAnimatorSet *animator = static_cast<CustomSceneNodeAnimatorSet *>(
        m_unk_7C[18]->getSetAnimator(1));
    animator->setAnimation(animationName, loop, speed);
    m_unk_7C[18]->setWeight(1, weight);
}

void NPCAnimationComponent::SaveLoad(CMemoryStream *stream)
{
    for (int i = 0; i < m_unk_1A8; ++i)
        m_unk_7C[i]->DeserializeWeights(stream);

    for (int i = 0; i < m_unk_1AC; ++i) {
        int animationId;
        bool loop;
        float speed;
        int unusedAnimationId;

        stream->Read(animationId);
        stream->Read(loop);
        stream->Read(speed);
        m_unk_1C[i]->setAnimation(animationId, loop, speed);
        stream->Read(unusedAnimationId);
        if (animationId >= 0)
            m_unk_1C[i]->setAnimation(animationId, loop, speed);
    }
}

void NPCAnimationComponent::SetMoveAnimations(int animationSet)
{
    static const int kTransitionDuration = 850;

    for (int i = 0; i < m_unk_174; ++i) {
        if (animationSet == 9) {
            for (int j = 0;
                 j < static_cast<int>(m_unk_28[13]->m_unk_28.size()); ++j)
                m_unk_7C[13]->setTransition(j, kTransitionDuration);
        }

        m_unk_1C[i]->setAnimation(MOVE_ANIM_NAMES[animationSet][i],
                                  i <= m_unk_174 - 5, 1.0f);
    }

    m_unk_1A0 = animationSet;
}

void NPCAnimationComponent::SaveSave(CMemoryStream *stream)
{
    for (int i = 0; i < m_unk_1A8; ++i)
        m_unk_7C[i]->SerializeWeights(stream);

    for (int i = 0; i < m_unk_1AC; ++i) {
        CustomSceneNodeAnimatorSet *animator = m_unk_1C[i];
        stream->Write(animator->m_unk_E0);
        stream->Write(animator->getTimelineCtrl()->getLoop());
        stream->Write(animator->getTimelineCtrl()->getScale());
        stream->Write(animator->m_motionParam);
    }
}

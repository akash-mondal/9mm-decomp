#include "game/BlendController.h"
#include "game/CustomSceneNodeAnimatorBlender.h"
#include "game/CustomSceneNodeAnimatorSet.h"
#include "game/PlayerAnimationComponent.h"
#include "game/CMemoryStream.h"
#include "glitch/collada/CTimelineController.h"
#include "glitch/scene/ITimelineController.h"

BlendController::BlendController()
    : m_blendController(NULL),
      m_unk_4(-1),
      m_unk_8(0),
      m_rootAnimator(NULL)
{
}

void BlendController::update(int delta)
{
    if (!m_rootAnimator)
        return;

    for (int i = 0; i < static_cast<int>(m_unk_8); ++i) {
        float targetWeight = m_unk_C[i] ? *m_unk_C[i] : m_unk_18[i];
        float transitionSpeed = m_unk_24[i];

        if (transitionSpeed < 0.0f) {
            m_rootAnimator->m_unk_34[i] = targetWeight;
            continue;
        }

        float currentWeight = m_rootAnimator->m_unk_34[i];
        if (currentWeight < targetWeight) {
            float nextWeight = transitionSpeed * static_cast<float>(delta) + currentWeight;
            m_rootAnimator->m_unk_34[i] = (targetWeight < nextWeight) ? targetWeight : nextWeight;
        } else if (targetWeight < currentWeight) {
            float nextWeight = currentWeight - transitionSpeed * static_cast<float>(delta);
            m_rootAnimator->m_unk_34[i] = (targetWeight < nextWeight) ? nextWeight : targetWeight;
        }
    }
}

void BlendController::setWeight(int index, float weight)
{
    m_unk_18[index] = weight;
    m_unk_C[index] = NULL;
}

void BlendController::setWeight(int index, float *weight)
{
    m_unk_C[index] = weight;
}

float BlendController::getWeight(int index)
{
    float *weight = m_unk_C[index];
    if (weight)
        return *weight;
    return m_unk_18[index];
}

void BlendController::setTransition(int index, int duration)
{
    m_unk_24[index] = duration ? 1.0f / static_cast<float>(duration) : -1.0f;
}

CustomSceneNodeAnimatorBlender *BlendController::getRootAnimator()
{
    return m_rootAnimator;
}

glitch::collada::ISceneNodeAnimator *BlendController::getSetAnimator(int index)
{
    if (m_rootAnimator->m_unk_28[index]->getType() == 0xb)
        return m_rootAnimator->m_unk_28[index];
    return NULL;
}

void BlendController::init(CustomSceneNodeAnimatorBlender *rootAnimator, IComponent *component)
{
    m_rootAnimator = rootAnimator;
    m_playerAnimationComponent = static_cast<PlayerAnimationComponent *>(component);
    m_unk_8 = (reinterpret_cast<int>(rootAnimator->m_unk_28.end().base()) -
               reinterpret_cast<int>(rootAnimator->m_unk_28.begin().base())) >> 2;
    m_unk_C.resize(m_unk_8, NULL);
    m_unk_18.resize(m_unk_8, 0.0f);
    m_unk_24.resize(m_unk_8, 0.0f);

    for (int i = 0; i < static_cast<int>(m_unk_8); ++i) {
        m_unk_C[i] = NULL;
        m_unk_18[i] = 1.0f;
        m_unk_24[i] = -1.0f;
    }

    m_rootAnimator->m_blendController = this;
}

void BlendController::DeserializeWeights(CMemoryStream *stream)
{
    for (int i = 0; i < static_cast<int>(m_unk_8); ++i) {
        float weight;
        stream->Read(weight);
        m_rootAnimator->m_unk_34[i] = weight;
        stream->Read(m_unk_18[i]);
    }
}

void BlendController::SerializeWeights(CMemoryStream *stream)
{
    for (int i = 0; i < static_cast<int>(m_unk_8); ++i) {
        stream->Write(m_rootAnimator->m_unk_34[i]);
        stream->Write(m_unk_18[i]);
    }
}

void BlendController::setSpeed(float speed)
{
    for (int i = 0; i < static_cast<int>(m_unk_8); ++i) {
        if (m_rootAnimator->m_unk_28[i]->getType() == 0xb) {
            glitch::collada::ISceneNodeAnimator *animator = m_rootAnimator->m_unk_28[i];
            if (animator) {
                animator->getTimelineCtrl()->setScale(speed);
                continue;
            }
        }

        if (m_rootAnimator->m_unk_28[i]->getType() == 0xc) {
            CustomSceneNodeAnimatorBlender *blender =
                static_cast<CustomSceneNodeAnimatorBlender *>(m_rootAnimator->m_unk_28[i]);
            if (blender && blender->m_blendController)
                blender->m_blendController->setSpeed(speed);
        }
    }
}

void BlendController::syncWith(CustomSceneNodeAnimatorSet *animatorSet, int param)
{
    if (animatorSet) {
        glitch::collada::CTimelineController *timeline =
            static_cast<glitch::collada::CTimelineController *>(animatorSet->getTimelineCtrl());
        m_unk_40 = (timeline->m_unk_2C - timeline->m_unk_20) / timeline->m_unk_24;
    } else {
        m_unk_40 = -1.0f;
    }

    for (int i = 0; i < static_cast<int>(m_unk_8); ++i) {
        float *weightPtr = m_unk_C[i];
        float weight = weightPtr ? *weightPtr : m_unk_18[i];
        if (!(weight > 0.0f) && !(m_rootAnimator->m_unk_34[i] > 0.0f))
            continue;

        if (m_rootAnimator->m_unk_28[i]->getType() == 0xb) {
            CustomSceneNodeAnimatorSet *setAnimator =
                static_cast<CustomSceneNodeAnimatorSet *>(m_rootAnimator->m_unk_28[i]);
            if (setAnimator) {
                setAnimator->syncTo(animatorSet, param);
                continue;
            }
        }

        if (m_rootAnimator->m_unk_28[i]->getType() == 0xc) {
            CustomSceneNodeAnimatorBlender *blender =
                static_cast<CustomSceneNodeAnimatorBlender *>(m_rootAnimator->m_unk_28[i]);
            if (blender && blender->m_blendController)
                blender->m_blendController->syncWith(animatorSet, param);
        }
    }
}

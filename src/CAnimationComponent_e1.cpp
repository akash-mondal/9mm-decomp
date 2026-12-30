#include "game/CAnimationComponent.h"
#include "game/CCollisionComponent.h"
#include "game/CComponentAnimated.h"
#include "game/CGameObject.h"
#include "game/CMemoryStream.h"
#include "game/CustomSceneNodeAnimatorSet.h"
#include "glitch/collada/CAnimationSet.h"
#include "glitch/collada/CColladaDatabase.h"
#include "glitch/collada/CSceneNodeAnimatorBlender.h"
#include "glitch/collada/CEventsManager.h"
#include "glitch/collada/CTimelineController.h"
#include "glitch/collada/SAnimationClip.h"
#include "glitch/collada/SLibraryAnimationClips.h"
#include "glitch/core/vector3d.h"

void CAnimationComponent::PlayAnimation(const char *animationName, int priority)
{
    int animationId = GetAnimnationIdFromName(animationName);
    if (animationId >= 0)
        PlayAnimation(animationId, priority);
}

void CAnimationComponent::ResetComponent()
{
}

int CAnimationComponent::GetType() const
{
    return 0xC;
}

void CAnimationComponent::RotateHeadTo(CGameObject *target)
{
    if (m_unk_220 != NULL)
        m_gameObject = target;
}

bool CAnimationComponent::IsCurrentAnimationFinished(void *componentData)
{
    if (componentData == NULL)
        return true;

    CAnimationComponent *component = static_cast<CAnimationComponent *>(componentData);
    if (component->m_unk_14 == 0)
        return true;

    return component->m_unk_40 && !component->m_unk_34;
}

void CAnimationComponent::SaveSave(CMemoryStream *stream)
{
    int animationId = -1;
    if (m_unk_14 != 0)
        animationId = m_unk_20;

    stream->WriteInt(animationId);
    stream->WriteBool(m_unk_34);
    stream->Write(m_unk_3C);
}

void CAnimationComponent::PlayAnimationOnController(int controllerIndex, int animationId)
{
    if (m_unk_14 == 0)
        return;

    SAnimationController &controller = m_controllers[controllerIndex];
    if (controller.m_unk_20 != animationId) {
        if (m_animationSet.get() != NULL) {
            const glitch::collada::SLibraryAnimationClips *library =
                m_animationSet->getDatabase(0)->getAnimationClipLibrary();
            const glitch::collada::SAnimationClip &clip = library->m_unk_4[animationId];

            controller.m_unk_28 = clip.m_unk_4;
            controller.m_unk_2C = clip.m_unk_8;
            controller.m_unk_24 = clip.m_unk_8 - clip.m_unk_4;
        }

        controller.m_unk_20 = animationId;
        controller.m_unk_30 = 1.0f;

        if (m_unk_13C != NULL && m_unk_140 >= 0) {
            glitch::core::vector3df startValue(0.0f, 0.0f, 0.0f);
            glitch::core::vector3df endValue(0.0f, 0.0f, 0.0f);

            controller.m_customSceneNodeAnimatorSet->getAnimationValue(
                m_unk_140, controller.m_unk_28, &startValue);
            controller.m_customSceneNodeAnimatorSet->getAnimationValue(
                m_unk_140, controller.m_unk_2C, &endValue);

            controller.m_unk_44 = endValue.X - startValue.X;
            controller.m_unk_48 = endValue.Y - startValue.Y;
            controller.m_unk_4C = endValue.Z - startValue.Z;
        }
    }

    controller.m_unk_3C = 0;
    controller.m_unk_40 = false;
    controller.m_unk_38 = 0;
}

void CAnimationComponent::PlayAnimation(int animationId, int priority)
{
    if (m_unk_14 == 0 || animationId == -1)
        return;

    if (m_componentAnimated->m_unk_11) {
        m_unk_110[3]->m_unk_34[0] = 1.0f;
        m_unk_110[3]->m_unk_34[1] = 0.0f;

        if (m_componentAnimated->m_unk_12) {
            m_unk_110[1]->m_unk_34[0] = 1.0f;
            m_unk_110[1]->m_unk_34[1] = 0.0f;
        }
    } else if (m_componentAnimated->m_unk_12) {
        SAnimationController &activeController = m_controllers[0];
        SAnimationController &fallbackController = m_controllers[1];

        fallbackController.m_unk_20 = activeController.m_unk_20;
        fallbackController.m_unk_24 = activeController.m_unk_24;
        fallbackController.m_unk_28 = activeController.m_unk_28;
        fallbackController.m_unk_2C = activeController.m_unk_2C;
        fallbackController.m_unk_30 = activeController.m_unk_30;
        fallbackController.m_unk_3C = activeController.m_unk_3C;
        fallbackController.m_unk_40 = activeController.m_unk_40;
        fallbackController.m_unk_44 = activeController.m_unk_44;
        fallbackController.m_unk_48 = activeController.m_unk_48;
        fallbackController.m_unk_4C = activeController.m_unk_4C;
        fallbackController.m_unk_38 = activeController.m_unk_38;
        fallbackController.m_unk_34 = false;

        m_unk_120 = priority;
        m_unk_124 = priority;

        if (priority > 0) {
            m_unk_110[0]->m_unk_34[0] = 0.0f;
            m_unk_110[0]->m_unk_34[1] = 1.0f;
        } else {
            m_unk_110[0]->m_unk_34[0] = 1.0f;
            m_unk_110[0]->m_unk_34[1] = 0.0f;
        }
    }

    PlayAnimationOnController(0, animationId);
}

void CAnimationComponent::SaveLoad(CMemoryStream *stream)
{
    PlayAnimation(stream->ReadInt(), 0);
    m_unk_34 = stream->ReadBool();
    m_unk_3C = stream->ReadInt();
}

int CAnimationComponent::GetAnimnationIdFromName(const char *animationName)
{
    if (m_unk_14 == 0 || animationName == NULL || m_animationSet.get() == NULL)
        return -1;

    const glitch::collada::SLibraryAnimationClips *library =
        m_animationSet->getDatabase(0)->getAnimationClipLibrary();
    for (int i = 0; i < library->m_unk_0; ++i) {
        if (strcmp(library->m_unk_4[i].pad_0, animationName) == 0)
            return i;
    }
    return -1;
}

CAnimationComponent::~CAnimationComponent()
{
    m_unk_10 = NULL;
    m_animationSet = NULL;

    if (m_unk_110[3] != NULL) {
        m_unk_110[3]->drop();
        m_unk_110[3] = NULL;
    }

    for (int i = 0; i < m_unk_14; ++i) {
        SAnimationController &controller = m_controllers[i];

        if (controller.m_timelineController != NULL) {
            controller.m_timelineController->drop();
            controller.m_timelineController = NULL;
        }
        if (controller.m_customSceneNodeAnimatorSet != NULL) {
            controller.m_customSceneNodeAnimatorSet->drop();
            controller.m_customSceneNodeAnimatorSet = NULL;
        }
        if (controller.m_eventsManager != NULL) {
            controller.m_eventsManager->drop();
            controller.m_eventsManager = NULL;
        }
    }

    for (int i = 0; i < m_unk_18; ++i) {
        if (m_unk_110[i] != NULL) {
            m_unk_110[i]->drop();
            m_unk_110[i] = NULL;
        }
    }

    if (m_componentAnimated != NULL && m_componentAnimated != m_unk_8)
        delete m_componentAnimated;
}

void CAnimationComponent::ReInit()
{
    if (IComponent::m_gameObject->m_unk_7C == 0x4E22)
        IComponent::m_gameObject->Enable(false);
}

void CAnimationComponent::Init()
{
    int animationId = 0;
    if (!m_componentAnimated->m_unk_8.empty())
        animationId = GetAnimnationIdFromName(m_componentAnimated->m_unk_8.c_str());

    m_unk_20C = -1;
    m_unk_210 = -1;
    m_unk_214 = 0;
    PlayAnimation(animationId, 0);

    float animationSpeed = m_componentAnimated->m_unk_C;
    if (m_unk_14 != 0) {
        float oldSpeed = m_unk_30;
        m_unk_30 = animationSpeed;
        if ((0.0f > oldSpeed) != (0.0f > animationSpeed))
            m_unk_3C = m_unk_24 - 1 - m_unk_3C;

        if (m_unk_14 != 0)
            m_unk_34 = m_componentAnimated->m_unk_10;
    }

    Update(0);
    m_collisionComponent = static_cast<CCollisionComponent *>(
        IComponent::m_gameObject->GetComponent(0xE));
    m_gameObject = NULL;
    ReInit();
}

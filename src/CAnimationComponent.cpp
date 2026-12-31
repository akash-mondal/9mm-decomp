#include "game/Application.h"
#include "glitch/collada/STriggeredEvent.h"
#include "glitch/core/irrMath.h"
#include "game/CAnimationComponent.h"
#include "game/CLevel.h"
#include "game/CCollisionComponent.h"
#include "game/CComponentAnimated.h"
#include "game/CContainerFilter.h"
#include "game/CContainerFilterNode.h"
#include "game/CGameObject.h"
#include "game/CMemoryStream.h"
#include "game/CustomSceneNodeAnimatorBlender.h"
#include "game/CustomSceneNodeAnimatorMixer.h"
#include "game/CustomSceneNodeAnimatorSet.h"
#include "game/VoxSoundManager.h"
#include "glitch/collada/CAnimationSet.h"
#include "glitch/collada/CColladaDatabase.h"
#include "glitch/collada/CEventsManager.h"
#include "glitch/collada/CSceneNodeAnimatorBlender.h"
#include "glitch/collada/CTimelineController.h"
#include "glitch/collada/SAnimationClip.h"
#include "glitch/collada/SLibraryAnimationClips.h"
#include "glitch/core/CMatrix4.h"
#include "glitch/core/quaternion.h"
#include "glitch/core/vector3d.h"
#include "glitch/ps/PSConstants.h"
#include "glitch/scene/ISceneNode.h"
#include <stdio.h>

namespace glitch {
namespace core {
void tolower(char *dst, const char *src);
}
}

extern void AnimationEventCallback(const glitch::collada::STriggeredEvent &, void *);

static const float kDegToRad = 0.017453292519943295f;

void CAnimationComponent::ResetComponent()
{
}

int CAnimationComponent::GetType() const
{
    return 0xC;
}

bool CAnimationComponent::UpdateAnimationController(int controllerIndex, int dt)
{
    if (m_controllers[controllerIndex].m_unk_20 == -1)
        return true;

    const int oldTime = m_controllers[controllerIndex].GetTime();
    const int elapsed = static_cast<int>(dt * glitch::core::abs_(m_controllers[controllerIndex].m_unk_30));
    const bool wasFinished = m_controllers[controllerIndex].m_unk_40;
    m_controllers[controllerIndex].m_unk_40 =
        m_controllers[controllerIndex].m_unk_3C + elapsed >= m_controllers[controllerIndex].m_unk_24;
    m_controllers[controllerIndex].m_unk_3C += elapsed;
    if (m_controllers[controllerIndex].m_unk_40) {
        if (!m_controllers[controllerIndex].m_unk_34)
            m_controllers[controllerIndex].m_unk_3C = m_controllers[controllerIndex].m_unk_24 - 1;
        else if (m_controllers[controllerIndex].m_unk_24 != 0)
            m_controllers[controllerIndex].m_unk_3C = m_controllers[controllerIndex].m_unk_3C % m_controllers[controllerIndex].m_unk_24;
        else
            m_controllers[controllerIndex].m_unk_3C = -1;
    }
    const int time = m_controllers[controllerIndex].GetTime();

    m_controllers[controllerIndex].m_timelineController->setClip(m_controllers[controllerIndex].m_unk_20);
    m_controllers[controllerIndex].m_timelineController->setRange(time, time, true);

    if (m_controllers[controllerIndex].m_eventsManager) {
        if (m_controllers[controllerIndex].m_unk_30 < 0.0f) {
            if (time > oldTime) {
                m_controllers[controllerIndex].m_eventsManager->onUpdate(m_controllers[controllerIndex].m_unk_28, oldTime, m_controllers[controllerIndex].m_unk_28, m_controllers[controllerIndex].m_unk_2C);
                m_controllers[controllerIndex].m_eventsManager->onUpdate(time, m_controllers[controllerIndex].m_unk_2C, m_controllers[controllerIndex].m_unk_28, m_controllers[controllerIndex].m_unk_2C);
            } else {
                m_controllers[controllerIndex].m_eventsManager->onUpdate(time, oldTime, m_controllers[controllerIndex].m_unk_28, m_controllers[controllerIndex].m_unk_2C);
            }
        } else {
            if (time < oldTime) {
                m_controllers[controllerIndex].m_eventsManager->onUpdate(oldTime, m_controllers[controllerIndex].m_unk_2C, m_controllers[controllerIndex].m_unk_28, m_controllers[controllerIndex].m_unk_2C);
                m_controllers[controllerIndex].m_eventsManager->onUpdate(m_controllers[controllerIndex].m_unk_28, time, m_controllers[controllerIndex].m_unk_28, m_controllers[controllerIndex].m_unk_2C);
            } else {
                m_controllers[controllerIndex].m_eventsManager->onUpdate(oldTime, time, m_controllers[controllerIndex].m_unk_28, m_controllers[controllerIndex].m_unk_2C);
            }
        }
    }

    if (!wasFinished && m_controllers[controllerIndex].m_unk_40) {
        ++m_controllers[controllerIndex].m_unk_38;
        if (m_controllers[controllerIndex].IsFinished())
            return false;
    }
    return true;
}

void CAnimationComponent::RotateHeadTo(CGameObject *target)
{
    if (m_unk_220 != NULL)
        m_gameObject = target;
}

bool CAnimationComponent::IsCurrentAnimationFinished(void *componentData)
{
    const CAnimationComponent *component = static_cast<CAnimationComponent *>(componentData);
    return component ? component->IsAnimationFinished() : true;
}

void CAnimationComponent::SaveSave(CMemoryStream *stream)
{
    int animationId = -1;
    if (m_unk_14 != 0)
        animationId = m_controllers[0].m_unk_20;

    stream->WriteInt(animationId);
    stream->WriteBool(m_controllers[0].m_unk_34);
    stream->Write(m_controllers[0].m_unk_3C);
}

void CAnimationComponent::PlayAnimationOnController(int controllerIndex, int animationId)
{
    if (m_unk_14 == 0)
        return;

    SAnimationController &controller = m_controllers[controllerIndex];
    if (controller.m_unk_20 != animationId) {
        if (m_animationSet != NULL) {
            const glitch::collada::SLibraryAnimationClips *library =
                m_animationSet->getDatabase(0)->getAnimationClipLibrary();

            controller.m_unk_28 = library->m_unk_4[animationId].m_unk_4;
            controller.m_unk_2C = library->m_unk_4[animationId].m_unk_8;
            controller.m_unk_24 = library->m_unk_4[animationId].m_unk_8 -
                                  library->m_unk_4[animationId].m_unk_4;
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

            controller.m_unk_44 = endValue - startValue;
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
        m_unk_11C->m_unk_34[0] = 1.0f;
        m_unk_11C->m_unk_34[1] = 0.0f;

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
        fallbackController.m_unk_38 = activeController.m_unk_38;
        fallbackController.m_unk_34 = false;

        m_unk_120[0] = priority;
        m_unk_120[1] = priority;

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
    m_controllers[0].m_unk_34 = stream->ReadBool();
    m_controllers[0].m_unk_3C = stream->ReadInt();
}

int CAnimationComponent::GetAnimnationIdFromName(const char *animationName)
{
    if (m_unk_14 && animationName != NULL) {
        if (m_animationSet == NULL)
            return -1;

        const glitch::collada::SLibraryAnimationClips *library =
            m_animationSet->getDatabase(0)->getAnimationClipLibrary();
        for (int i = 0; i < library->m_unk_0; ++i) {
            if (strcmp(library->m_unk_4[i].pad_0, animationName) == 0)
                return i;
        }
    }
    return -1;
}

CAnimationComponent::~CAnimationComponent()
{
    m_unk_10 = NULL;
    if (m_animationSet != NULL) {
        m_animationSet->drop();
        m_animationSet = NULL;
    }

    if (m_unk_11C != NULL) {
        m_unk_11C->drop();
        m_unk_11C = NULL;
    }

    int controllerIndex = 0;
    while (controllerIndex < m_unk_14) {
        SAnimationController &controller = m_controllers[controllerIndex];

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
        ++controllerIndex;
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
        bool oldSpeedNegative = 0.0f > m_controllers[0].m_unk_30;
        m_controllers[0].m_unk_30 = animationSpeed;
        if ((0.0f > animationSpeed) != oldSpeedNegative)
            m_controllers[0].m_unk_3C = m_controllers[0].m_unk_24 - 1 - m_controllers[0].m_unk_3C;
    }
    bool enabled = m_componentAnimated->m_unk_10;
    if (m_unk_14 != 0)
        m_controllers[0].m_unk_34 = enabled;

    Update(0);
    m_collisionComponent = static_cast<CCollisionComponent *>(
        IComponent::m_gameObject->GetComponent(0xE));
    m_gameObject = NULL;
    ReInit();
}

CAnimationComponent::CAnimationComponent(CGameObject *owner)
    : IComponent(owner),
      m_unk_10(NULL),
      m_unk_14(0),
      m_unk_18(0),
      m_animationSet(NULL),
      m_unk_11C(NULL),
      m_unk_13C(NULL),
      m_unk_140(-1),
      m_unk_144(false),
      m_unk_148(0),
      m_unk_14C(0.0f, 0.0f, 0.0f),
      m_unk_20C(-1),
      m_unk_210(-1),
      m_collisionComponent(NULL),
      m_unk_220(NULL),
      m_gameObject(NULL)
{
    memset(m_controllers, 0, sizeof(m_controllers));
    memset(m_unk_120, 0, sizeof(m_unk_120));
    memset(m_unk_110, 0, sizeof(m_unk_110));
    for (int i = 0; i < 4; ++i)
        m_controllers[i].m_unk_20 = -1;
}

void CAnimationComponent::InitBlender(
    glitch::collada::CSceneNodeAnimatorBlender *blender,
    glitch::collada::ISceneNodeAnimator *animator,
    glitch::collada::ISceneNodeAnimator *secondaryAnimator)
{
    blender->addAnimator(animator);
    blender->addAnimator(secondaryAnimator);

    blender->compile(NULL);
    blender->m_unk_34[0] = 1.0f;
    blender->m_unk_34[1] = 0.0f;
}

void CAnimationComponent::ConstructAnimators()
{
    if (!IComponent::m_gameObject)
        return;

    m_unk_10 = IComponent::m_gameObject->GetSceneNode();
    if (m_unk_10) {
        m_unk_10->removeAnimators();
        m_unk_14 = 1;
        m_unk_18 = 0;
        if (m_componentAnimated->m_unk_4.empty()) {
            m_unk_14 = 0;
            return;
        }
        if (m_componentAnimated->m_unk_12) {
            m_unk_14 = 2;
            m_unk_18 = 1;
        }
        if (m_componentAnimated->m_unk_11) {
            m_unk_14 *= 2;
            m_unk_18 = m_unk_18 * 2 + 1;
        }

        {
            glitch::collada::CColladaDatabase database(
                m_componentAnimated->m_unk_4.c_str(), &glitch::collada::CColladaDatabase::DefaultFactory);
            m_animationSet = new glitch::collada::CAnimationSet();
            m_animationSet->addAnimationLibrary(database);
            m_animationSet->compile();
        }

        for (int i = 0; i < m_unk_14; ++i) {
            m_controllers[i].m_timelineController = new glitch::collada::CTimelineController();
            m_controllers[i].m_customSceneNodeAnimatorSet = new CustomSceneNodeAnimatorSet(m_animationSet);
            if (!m_componentAnimated->m_unk_22)
                m_controllers[i].m_customSceneNodeAnimatorSet->ISceneNodeAnimator::m_unk_C =
                    glitch::collada::ISceneNodeAnimator::EIM_STEP;
            m_controllers[i].m_customSceneNodeAnimatorSet->setTimelineCtrl(m_controllers[i].m_timelineController);
            m_controllers[i].m_eventsManager = m_controllers[i].m_customSceneNodeAnimatorSet->m_eventsManager;
            if (m_controllers[i].m_eventsManager) {
                m_controllers[i].m_eventsManager->grab();
                m_controllers[i].m_eventsManager->setCallback(AnimationEventCallback, this);
            }
            m_controllers[i].m_customSceneNodeAnimatorSet->removeEventsManager();
        }

        for (int i = 0; i < m_unk_18; ++i) {
            m_unk_110[i] = new CustomSceneNodeAnimatorBlender();
            m_unk_110[i]->setTimelineCtrl(NULL);
            m_unk_110[i]->removeEventsManager();
        }

        m_unk_138 = NULL;
        if (m_componentAnimated->m_unk_11) {
            m_unk_130 = NULL;
            m_unk_134 = NULL;
            if (m_componentAnimated->m_unk_12) {
                InitBlender(m_unk_110[1], m_controllers[0].m_customSceneNodeAnimatorSet,
                            m_controllers[1].m_customSceneNodeAnimatorSet);
                InitBlender(m_unk_110[2], m_controllers[2].m_customSceneNodeAnimatorSet,
                            m_controllers[3].m_customSceneNodeAnimatorSet);
                m_unk_130 = m_unk_110[1];
                m_unk_134 = m_unk_110[2];
            } else {
                m_unk_130 = m_controllers[0].m_customSceneNodeAnimatorSet;
                m_unk_134 = m_controllers[1].m_customSceneNodeAnimatorSet;
            }
            m_unk_11C = new CustomSceneNodeAnimatorMixer();
            m_unk_11C->setTimelineCtrl(NULL);
            m_unk_11C->removeEventsManager();
            m_unk_11C->addAnimator(m_unk_130);
            m_unk_11C->addAnimator(m_unk_134);
            m_unk_11C->compile(NULL);
            m_unk_138 = m_unk_11C;
        } else if (m_componentAnimated->m_unk_12) {
            InitBlender(m_unk_110[0], m_controllers[0].m_customSceneNodeAnimatorSet,
                        m_controllers[1].m_customSceneNodeAnimatorSet);
            m_unk_138 = m_unk_110[0];
        } else {
            m_unk_138 = m_controllers[0].m_customSceneNodeAnimatorSet;
        }
        m_unk_138->onBind(m_unk_10);
    }

    m_unk_220 = m_unk_10->getSceneNodeFromUID("Bip01_Head-node");
    if (!m_unk_220)
        m_unk_220 = m_unk_10->getSceneNodeFromUID("Bip001_Head-node");
}

void CAnimationComponent::UpdateHeadRotation()
{
    if (!m_unk_220 || !CAnimationComponent::m_gameObject)
        return;

    float maxAngle = 50.0f;
    float targetYaw = 0.0f;

    glitch::core::vector3df direction;
    glitch::core::vector3df forward = IComponent::m_gameObject->m_unk_A8;
    glitch::core::vector3df right = IComponent::m_gameObject->m_unk_9C;
    glitch::core::vector3df target = CAnimationComponent::m_gameObject->m_unk_58;
    glitch::core::vector3df toTarget = target - m_unk_220->getAbsolutePosition();
    toTarget.Z = 0.0f;
    toTarget.normalize();
    direction = toTarget;

    float angle = glitch::core::RADTODEG * acos(forward.dotProduct(direction));
    if (angle < 120.0f && angle > -120.0f) {
        const float rightAngle = glitch::core::RADTODEG * acos(right.dotProduct(direction));
        if (rightAngle <= 90.0f)
            angle = -angle;
        targetYaw = angle;
    }

    const float yaw = glitch::core::clamp(targetYaw, -maxAngle, maxAngle);
    glitch::core::matrix4 transformation(
        m_unk_220->getRelativeTransformation(), glitch::core::matrix4::E_CONSTRUCTOR_1);
    glitch::core::vector3df degrees = transformation.getRotationDegrees();
    degrees.X = yaw + degrees.X;
    transformation.setRotationRadians(degrees * kDegToRad);
    m_unk_220->setRelativeTransformation(transformation);
}

// what the finished-event of an animation carries
struct SAnimationFinished {
    int m_animationId;
    int m_controllerIndex;
};

enum { FINISHED_CONTROLLER_0 = 1, FINISHED_CONTROLLER_1 = 2 };

enum {
    KEEP_POSITION_X = 0x01,
    KEEP_POSITION_Y = 0x02,
    KEEP_POSITION_Z = 0x04,
    KEEP_ROTATION_Z = 0x08,
    KEEP_ROTATION_Y = 0x10,
    KEEP_ROTATION_X = 0x20
};

void CAnimationComponent::Update(int dt)
{
    if (m_unk_14 == 0)
        return;

    int finished = 0;
    if (m_componentAnimated->m_unk_11) {
        if (m_componentAnimated->m_unk_12) {
            if (!UpdateAnimationController(0, dt))
            finished |= FINISHED_CONTROLLER_0;
            if (!UpdateAnimationController(2, dt))
                finished |= FINISHED_CONTROLLER_1;
            UpdateAnimationController(3, dt);
        } else {
            if (!UpdateAnimationController(0, dt))
            finished |= FINISHED_CONTROLLER_0;
            if (!UpdateAnimationController(1, dt))
                finished |= FINISHED_CONTROLLER_1;
        }
    } else if (m_componentAnimated->m_unk_12) {
        if (!UpdateAnimationController(0, dt))
            finished |= FINISHED_CONTROLLER_0;
        if (m_unk_120[0] > 0) {
            m_unk_120[0] -= dt;
            if (m_unk_120[0] < 0) {
                m_unk_120[0] = 0;
                m_unk_110[0]->m_unk_34[0] = 1.0f;
                m_unk_110[0]->m_unk_34[1] = 0.0f;
                m_controllers[1].m_unk_20 = -1;
            } else {
                UpdateAnimationController(1, dt);
                const float weight = static_cast<float>(m_unk_120[0]) / static_cast<float>(m_unk_120[1]);
                m_unk_110[0]->m_unk_34[0] = 1.0f - weight;
                m_unk_110[0]->m_unk_34[1] = weight;
            }
        }
    } else {
        if (!UpdateAnimationController(0, dt))
            finished |= FINISHED_CONTROLLER_0;
    }

    glitch::core::vector3df oldPosition;
    glitch::core::quaternion oldRotation;
    if (m_unk_144 && m_unk_13C)
        oldPosition = m_unk_13C->getPosition();
    if (m_unk_158 && m_unk_13C)
        oldRotation = m_unk_13C->getRotation();

    m_unk_138->animateNode(NULL, 0);

    if (m_unk_144 && m_unk_13C) {
        glitch::core::vector3df delta;
        glitch::core::vector3df position = m_unk_13C->getPosition();
        delta = position - m_unk_14C;
        if (m_controllers[0].m_unk_34 && m_controllers[0].m_unk_40)
            delta += m_controllers[0].m_unk_44;

        if (m_unk_148 & KEEP_POSITION_X)
            position.X = oldPosition.X;
        else
            delta.X = 0.0f;
        if (m_unk_148 & KEEP_POSITION_Y)
            position.Y = oldPosition.Y;
        else
            delta.Y = 0.0f;
        if (m_unk_148 & KEEP_POSITION_Z)
            position.Z = oldPosition.Z;
        else
            delta.Z = 0.0f;

        m_unk_14C = m_unk_13C->getPosition();
        m_unk_13C->setPosition(position);
        m_unk_1A4.Notify(2, &delta);
    }

    if (m_unk_158 && m_unk_13C) {
        glitch::core::quaternion rotation = m_unk_13C->getRotation();
        glitch::core::vector3df delta;
        glitch::core::vector3df angles;
        rotation.toEulerDegree(angles);
        glitch::core::vector3df oldAngles;
        oldRotation.toEulerDegree(oldAngles);
        glitch::core::vector3df lastAngles;
        m_quaternion.toEulerDegree(lastAngles);
        delta = lastAngles - angles;

        if (m_unk_148 & KEEP_ROTATION_Z)
            angles.Z = oldAngles.Z;
        else
            delta.Z = 0.0f;
        if (m_unk_148 & KEEP_ROTATION_Y)
            angles.Y = oldAngles.Y;
        else
            delta.Y = 0.0f;
        if (m_unk_148 & KEEP_ROTATION_X)
            angles.X = oldAngles.X;
        else
            delta.X = 0.0f;

        m_quaternion = m_unk_13C->getRotation();
        glitch::core::matrix4 matrix;
        matrix.setRotationRadians(angles * kDegToRad);
        glitch::core::quaternion newRotation(matrix);
        m_unk_13C->setRotation(newRotation);
        m_unk_1A4.Notify(3, &delta);
    }

    if (finished) {
        if (m_componentAnimated->m_unk_11) {
            if (finished & FINISHED_CONTROLLER_0) {
                SAnimationFinished event;
                event.m_animationId = m_controllers[0].m_unk_20;
                event.m_controllerIndex = 0;
                m_unk_170.Notify(0, &event);
            }
            if (finished & FINISHED_CONTROLLER_1) {
                SAnimationFinished event;
                event.m_animationId = m_controllers[1].m_unk_20;
                event.m_controllerIndex = 1;
                m_unk_170.Notify(0, &event);
            }
        } else {
            SAnimationFinished event;
            event.m_animationId = m_controllers[0].m_unk_20;
            event.m_controllerIndex = 0;
            m_unk_170.Notify(0, &event);
        }
    }

    if (m_collisionComponent && !m_collisionComponent->IsStatic() && m_componentAnimated->m_unk_21)
        m_collisionComponent->UpdateDinamicCollision();
    UpdateHeadRotation();
}

void CAnimationComponent::HandleEvents(const char *eventName)
{
    const char *name = eventName;
    m_unk_1D8.Notify(5, &name);

    if (strncmp(eventName, "SFX_", 4) == 0 || strncmp(eventName, "sfx_", 4) == 0) {
        glitch::core::stringc soundName(eventName);
        glitch::core::tolower(&soundName[0], &*soundName.begin());
        VoxSoundManager::GetInstance()->Play(soundName.c_str(), IComponent::m_gameObject->m_unk_58, 0, false);
    }
    if (strncmp(eventName, "ENV_", 4) == 0 || strncmp(eventName, "env_", 4) == 0) {
        glitch::core::stringc soundName(eventName);
        glitch::core::tolower(&soundName[0], &*soundName.begin());
        VoxSoundManager::GetInstance()->PlayEvent(soundName.c_str(), IComponent::m_gameObject->m_unk_58, 0);
    }
}

void AnimationEventCallback(const glitch::collada::STriggeredEvent &event, void *component)
{
    if (component)
        static_cast<CAnimationComponent *>(component)->HandleEvents(event.m_unk_4);
}

inline CComponentAnimated::CComponentAnimated() {}

void CAnimationComponent::Load(CMemoryStream *stream)
{
    if (stream != NULL) {
        m_componentAnimated = new CComponentAnimated();
        m_componentAnimated->Load(stream);
    } else {
        m_componentAnimated = static_cast<CComponentAnimated *>(m_unk_8);
    }

    if (m_componentAnimated == NULL) {
        printf("assert %s failed(%d) %s\n", "m_pLocalTemplate", 0x82,
               "/Developer/Gameloft/9mm/trunk/prj/MacOsx/../../src/Gameplay/Core/Components/AnimationComponent.cpp");
    }

    ConstructAnimators();
}

void CAnimationComponent::PlayAnimation(const char *animationName, int priority)
{
    int animationId = GetAnimnationIdFromName(animationName);
    if (animationId >= 0)
        PlayAnimation(animationId, priority);
}

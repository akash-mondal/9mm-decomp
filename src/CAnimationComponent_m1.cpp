#include "game/CAnimationComponent.h"
#include "game/CComponentAnimated.h"
#include "game/CGameObject.h"
#include "game/CustomSceneNodeAnimatorBlender.h"
#include "game/CustomSceneNodeAnimatorMixer.h"
#include "game/CustomSceneNodeAnimatorSet.h"
#include "game/VoxSoundManager.h"
#include "glitch/collada/CAnimationSet.h"
#include "glitch/collada/CColladaDatabase.h"
#include "glitch/collada/CEventsManager.h"
#include "glitch/collada/CTimelineController.h"
#include "glitch/core/CMatrix4.h"
#include "glitch/scene/ISceneNode.h"

namespace glitch {
namespace core {
void tolower(char *dst, const char *src);
}
}

extern void AnimationEventCallback(const glitch::collada::STriggeredEvent &, void *);

static __attribute__((always_inline)) inline bool StartsWith4(const char *str, const char *prefix)
{
    for (int i = 0; i < 4; ++i) {
        if (str[i] != prefix[i]) {
            return false;
        }
        if (str[i] == '\0') {
            break;
        }
    }
    return true;
}

static const float kDegToRad = 0.017453292519943295f;
static const double kRadToDeg = 57.29577951308232;

bool CAnimationComponent::UpdateAnimationController(int controllerIndex, int dt)
{
    SAnimationController &ctrl = m_controllers[controllerIndex];
    if (ctrl.m_unk_20 == -1) {
        return true;
    }

    int prevTime = (ctrl.m_unk_30 >= 0.0f)
        ? (ctrl.m_unk_28 + ctrl.m_unk_3C)
        : (ctrl.m_unk_2C - ctrl.m_unk_3C);
    bool wasFinished = ctrl.m_unk_40;

    float absSpeed = (ctrl.m_unk_30 < 0.0f) ? -ctrl.m_unk_30 : ctrl.m_unk_30;
    int newElapsed = static_cast<int>(static_cast<float>(dt) * absSpeed) + ctrl.m_unk_3C;
    ctrl.m_unk_40 = (newElapsed >= ctrl.m_unk_24);
    ctrl.m_unk_3C = newElapsed;

    if (ctrl.m_unk_40) {
        if (ctrl.m_unk_34) {
            if (ctrl.m_unk_24 != 0) {
                ctrl.m_unk_3C = newElapsed % ctrl.m_unk_24;
            } else {
                ctrl.m_unk_3C = -1;
            }
        } else {
            ctrl.m_unk_3C = ctrl.m_unk_24 - 1;
        }
    }

    int currTime = (ctrl.m_unk_30 >= 0.0f)
        ? (ctrl.m_unk_28 + ctrl.m_unk_3C)
        : (ctrl.m_unk_2C - ctrl.m_unk_3C);

    ctrl.m_timelineController->setClip(ctrl.m_unk_20);
    ctrl.m_timelineController->setRange(currTime, currTime, true);

    if (ctrl.m_eventsManager) {
        if (ctrl.m_unk_30 < 0.0f) {
            if (prevTime < currTime) {
                ctrl.m_eventsManager->onUpdate(ctrl.m_unk_28, prevTime, ctrl.m_unk_28, ctrl.m_unk_2C);
                ctrl.m_eventsManager->onUpdate(currTime, ctrl.m_unk_2C, ctrl.m_unk_28, ctrl.m_unk_2C);
            } else {
                ctrl.m_eventsManager->onUpdate(currTime, prevTime, ctrl.m_unk_28, ctrl.m_unk_2C);
            }
        } else {
            if (prevTime > currTime) {
                ctrl.m_eventsManager->onUpdate(prevTime, ctrl.m_unk_2C, ctrl.m_unk_28, ctrl.m_unk_2C);
                ctrl.m_eventsManager->onUpdate(ctrl.m_unk_28, currTime, ctrl.m_unk_28, ctrl.m_unk_2C);
            } else {
                ctrl.m_eventsManager->onUpdate(prevTime, currTime, ctrl.m_unk_28, ctrl.m_unk_2C);
            }
        }
    }

    if (!wasFinished && ctrl.m_unk_40) {
        ++ctrl.m_unk_38;
        if (ctrl.m_unk_40) {
            return ctrl.m_unk_34;
        }
    }
    return true;
}

CAnimationComponent::CAnimationComponent(CGameObject *owner)
    : m_unk_10(NULL),
      m_unk_14(0),
      m_unk_18(0),
      m_animationSet(NULL),
      m_unk_13C(NULL),
      m_unk_140(-1),
      m_unk_144(false),
      m_unk_148(0),
      m_unk_14C(0.0f),
      m_unk_150(0.0f),
      m_unk_154(0.0f),
      m_unk_170(),
      m_unk_1A4(),
      m_unk_1D8(),
      m_unk_20C(-1),
      m_unk_210(-1),
      m_collisionComponent(NULL),
      m_unk_220(NULL),
      m_gameObject(NULL)
{
    IComponent::m_gameObject = owner;
    m_unk_8 = NULL;
    m_unk_C = 0;
    m_unk_D = true;

    m_unk_110[3] = NULL;

    m_quaternion.X = 0.0f;
    m_quaternion.Y = 0.0f;
    m_quaternion.Z = 0.0f;
    m_quaternion.W = 1.0f;

    std::memset(m_controllers, 0, sizeof(m_controllers));

    m_unk_120 = 0;
    m_unk_124 = 0;
    m_unk_128 = 0;
    m_unk_12C = 0;

    m_unk_110[0] = NULL;
    m_unk_110[1] = NULL;
    m_unk_110[2] = NULL;

    for (int i = 0; i < 4; ++i) {
        m_controllers[i].m_unk_20 = -1;
    }
}

void CAnimationComponent::UpdateHeadRotation()
{
    if (!m_unk_220 || !CAnimationComponent::m_gameObject) {
        return;
    }

    float maxAngle = 50.0f;
    float targetYaw = 0.0f;

    CGameObject *owner = IComponent::m_gameObject;
    CGameObject *target = CAnimationComponent::m_gameObject;

    glitch::core::vector3df headPos = m_unk_220->getAbsolutePosition();
    glitch::core::vector3df dir;
    dir.X = target->m_unk_58.X - headPos.X;
    dir.Y = target->m_unk_58.Y - headPos.Y;
    dir.Z = 0.0f;
    dir.normalize();

    float dotForward = owner->m_unk_A8.X * dir.X + owner->m_unk_A8.Y * dir.Y + owner->m_unk_A8.Z * dir.Z;
    float angle = static_cast<float>(kRadToDeg * std::acos(static_cast<double>(dotForward)));
    if (angle < 120.0f && angle > -120.0f) {
        float dotRight = owner->m_unk_9C * dir.X + owner->m_unk_A0 * dir.Y + owner->m_unk_A4 * dir.Z;
        float rightAngle = static_cast<float>(kRadToDeg * std::acos(static_cast<double>(dotRight)));
        if (rightAngle <= 90.0f) {
            angle = -angle;
        }
        targetYaw = angle;
    }

    float minAngle = -maxAngle;
    const float *clamped = &targetYaw;
    if (targetYaw < minAngle) {
        clamped = &minAngle;
    }
    if (*clamped >= maxAngle) {
        clamped = &maxAngle;
    }
    float yaw = *clamped;

    glitch::core::matrix4 mat(
        m_unk_220->getRelativeTransformation(),
        glitch::core::matrix4::E_CONSTRUCTOR_1);
    glitch::core::vector3df deg = mat.getRotationDegrees();
    glitch::core::vector3df rad;
    rad.X = (yaw + deg.X) * kDegToRad;
    rad.Y = deg.Y * kDegToRad;
    rad.Z = deg.Z * kDegToRad;
    mat.setRotationRadians(rad);
    m_unk_220->setRelativeTransformation(mat);
}

void CAnimationComponent::HandleEvents(const char *eventName)
{
    const char *nameArg = eventName;
    for (int i = 0; i < m_unk_1D8.m_unk_30; ++i) {
        m_unk_1D8.pad_0[i]->OnEvent(5, &nameArg);
    }

    if (StartsWith4(eventName, "SFX_") || StartsWith4(eventName, "sfx_")) {
        glitch::core::stringc lower(eventName);
        glitch::core::tolower(&lower[0], lower.c_str());
        if (!VoxSoundManager::Singleton) {
            printf("assert %s failed(%d) %s\n", "0 != Singleton", 61,
                   "../../src/IO/Audio/VoxSoundManager.h");
        }
        VoxSoundManager::Singleton->Play(
            lower.c_str(), IComponent::m_gameObject->m_unk_58, 0, false);
    }

    if (StartsWith4(eventName, "ENV_") || StartsWith4(eventName, "env_")) {
        glitch::core::stringc lower(eventName);
        glitch::core::tolower(&lower[0], lower.c_str());
        if (!VoxSoundManager::Singleton) {
            printf("assert %s failed(%d) %s\n", "0 != Singleton", 61,
                   "../../src/IO/Audio/VoxSoundManager.h");
        }
        VoxSoundManager::Singleton->PlayEvent(
            lower.c_str(), IComponent::m_gameObject->m_unk_58, 0);
    }
}

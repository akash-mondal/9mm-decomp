#include "glitch/ps/PSConstants.h"
#include "game/CCinematicComponent.h"
#include "game/CComponentCinematic.h"
#include "game/CGameObject.h"
#include "game/CAnimationComponent.h"
#include "game/TCinematicObject.h"
#include "game/CContainerTracksAnimatedObject.h"
#include "game/CContainerTracksAnimatedPos.h"
#include "game/CContainerTracksAnimatedScale.h"
#include "game/CContainerTrackPosEvent.h"
#include "game/CContainerTrackAnimatedScaleEvent.h"
#include "game/CContainerTrackAnimatedEvent.h"
#include "game/CContainerTrackCinematicCamera.h"
#include "game/CContainerTrackCinematicCameraEvent.h"
#include "game/CZonesManager.h"
#include "game/CLevel.h"
#include "game/CGameCamera.h"
#include "glitch/core/CMatrix4.h"
#include "glitch/core/quaternion.h"
#include "glitch/core/vector3d.h"
#include "glitch/scene/ICameraSceneNode.h"
#include "game/TScriptEvent.h"

const glitch::scene::ISceneNode *GetColladaCameraFromVisualScene(const glitch::scene::ISceneNode *, const char *);

glitch::core::quaternion CCinematicComponent::GetInterpolatedRotation(
    const glitch::core::vector3df &from, const glitch::core::vector3df &to,
    int fromTime, int toTime, int time)
{
    int currentTime = std::min(std::max(time, fromTime), toTime);

    const float degreesToRadians = 0.017453292f;

    if (fromTime == toTime) {
        glitch::core::matrix4 rotationMatrix(glitch::core::matrix4::E_CONSTRUCTOR_2);
        glitch::core::vector3df radians(degreesToRadians * from.X,
                                        degreesToRadians * from.Y,
                                        degreesToRadians * from.Z);
        rotationMatrix.setRotationRadians(radians);
        glitch::core::quaternion result;
        result = rotationMatrix;
        return result;
    }

    glitch::core::matrix4 fromMatrix(glitch::core::matrix4::E_CONSTRUCTOR_2);
    glitch::core::vector3df fromRadians(degreesToRadians * from.X,
                                        degreesToRadians * from.Y,
                                        degreesToRadians * from.Z);
    fromMatrix.setRotationRadians(fromRadians);
    glitch::core::quaternion fromRotation;
    fromRotation = fromMatrix;

    glitch::core::matrix4 toMatrix(glitch::core::matrix4::E_CONSTRUCTOR_2);
    glitch::core::vector3df toRadians(degreesToRadians * to.X,
                                      degreesToRadians * to.Y,
                                      degreesToRadians * to.Z);
    toMatrix.setRotationRadians(toRadians);
    glitch::core::quaternion toRotation;
    toRotation = toMatrix;

    glitch::core::quaternion result;
    result.X = 0.0f;
    result.Y = 0.0f;
    result.Z = 0.0f;
    result.W = 1.0f;
    result.slerp(fromRotation, toRotation,
                 static_cast<float>(currentTime - fromTime)
                     / static_cast<float>(toTime - fromTime));
    return result;
}

void CCinematicComponent::CreateAnimatedObjectsArray()
{
    if (m_unk_14.size() != 0)
        return;

    int animatedObjectCount = static_cast<int>(m_componentCinematic->m_unk_44.size());
    for (int i = 0; i < animatedObjectCount; ++i) {
        CContainerTracksAnimatedObject &tracks = m_componentCinematic->m_unk_44[i];
        int objectId = tracks.m_unk_0;

        if (CZonesManager::Singleton == 0)
            printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x56,
                   "../../src/Gameplay/Core/Zones/ZonesManager.h");

        CGameObject *gameObject = CZonesManager::Singleton->FindObject(objectId);
        if (gameObject == 0)
            printf("assert %s failed(%d) %s\n", "pObject", 0x172,
                   "/Developer/Gameloft/9mm/trunk/prj/MacOsx/../../src/Gameplay/Core/Components/Cinematics/CinematicComponent.cpp");

        TCinematicObject *cinematicObject = new TCinematicObject;
        cinematicObject->m_unk_20.X = 0.0f;
        cinematicObject->m_unk_20.Y = 0.0f;
        cinematicObject->m_unk_20.Z = 0.0f;
        cinematicObject->m_unk_20.W = 1.0f;
        cinematicObject->m_gameObject = gameObject;
        cinematicObject->m_unk_8 = gameObject->m_unk_58.X;
        cinematicObject->m_unk_C = gameObject->m_unk_58.Y;
        cinematicObject->m_unk_10 = gameObject->m_unk_58.Z;
        cinematicObject->m_unk_14 = gameObject->m_scale.X;
        cinematicObject->m_unk_18 = gameObject->m_scale.Y;
        cinematicObject->m_unk_1C = gameObject->m_scale.Z;
        gameObject->GetQuaternionRotation(cinematicObject->m_unk_20);
        cinematicObject->m_unk_4 = false;
        m_unk_14.push_back(cinematicObject);
    }

    if (m_unk_14.empty())
        return;

    glitch::scene::ISceneNode *sceneNode = m_unk_14[0]->m_gameObject->GetSceneNode();
    if (sceneNode != 0)
        m_sceneNode = GetColladaCameraFromVisualScene(sceneNode, 0);
}

void CCinematicComponent::UpdateCamera(int time)
{
    if (m_unk_34 || m_sceneNode != 0)
        return;
    if (m_componentCinematic->m_unk_38.size() == 0)
        return;

    CContainerTrackCinematicCamera &track = m_componentCinematic->m_unk_38[0];
    glitch::core::vector3df position = m_gameObject->m_unk_58;
    glitch::core::vector3df rotation = m_gameObject->m_unk_58;

    int previousEventIndex = -1;
    int nextEventIndex = -1;
    GetCamEventsForTime(track, time, previousEventIndex, nextEventIndex);
    if (nextEventIndex < 0)
        return;

    std::vector<CContainerTrackCinematicCameraEvent> &events = track;
    const CContainerTrackCinematicCameraEvent &nextEvent = events[nextEventIndex];
    const glitch::core::vector3df &nextPosition =
        *reinterpret_cast<const glitch::core::vector3df *>(&nextEvent.m_unk_8);
    const glitch::core::vector3df &nextTarget =
        *reinterpret_cast<const glitch::core::vector3df *>(&nextEvent.m_unk_14);

    if (previousEventIndex >= 0) {
        const CContainerTrackCinematicCameraEvent &previousEvent =
            events[previousEventIndex];
        const glitch::core::vector3df &previousPosition =
            *reinterpret_cast<const glitch::core::vector3df *>(&previousEvent.m_unk_8);
        const glitch::core::vector3df &previousTarget =
            *reinterpret_cast<const glitch::core::vector3df *>(&previousEvent.m_unk_14);

        glitch::core::vector3df interpolated = GetInterpolatedPosition(
            previousPosition, nextPosition, previousEvent.m_unk_0, nextEvent.m_unk_0, time);
        position.X += interpolated.X;
        position.Y += interpolated.Y;
        position.Z += interpolated.Z;

        interpolated = GetInterpolatedPosition(
            previousTarget, nextTarget, previousEvent.m_unk_0, nextEvent.m_unk_0, time);
        rotation.X += interpolated.X;
        rotation.Y += interpolated.Y;
        rotation.Z += interpolated.Z;
    } else {
        const glitch::core::vector3df zeroPosition(0.0f, 0.0f, 0.0f);
        glitch::core::vector3df interpolated = GetInterpolatedPosition(
            zeroPosition, nextPosition, 0, nextEvent.m_unk_0, time);
        position.X += interpolated.X;
        position.Y += interpolated.Y;
        position.Z += interpolated.Z;

        const glitch::core::vector3df zeroTarget(0.0f, 0.0f, 0.0f);
        interpolated = GetInterpolatedPosition(zeroTarget, nextTarget, 0, nextEvent.m_unk_0, time);
        rotation.X += interpolated.X;
        rotation.Y += interpolated.Y;
        rotation.Z += interpolated.Z;
    }

    CGameCamera *camera = CLevel::GetLevel()->m_gameCamera;
    camera->SetPosition(position);
    static_cast<glitch::scene::ICameraSceneNode *>(camera->m_unk_20C)->setTarget(rotation);
}

void CCinematicComponent::UpdateAnimations(int time)
{
    for (int i = 0; i < static_cast<int>(m_unk_14.size()); ++i) {
        CGameObject *gameObject = m_unk_14[i]->m_gameObject;
        CAnimationComponent *animation = gameObject->m_animationComponent;
        if (animation == 0)
            continue;

        CContainerTracksAnimatedObject &tracks = m_componentCinematic->m_unk_44[i];
        CContainerTrackAnimatedEvent *event = GetLeftTrackEvent(tracks, time);
        if (event == 0 || event->m_unk_0.empty())
            continue;

        const char *animationName = event->m_unk_0.c_str();
        int startTime = event->m_unk_C;
        int endTime = event->m_unk_10;
        float speed = event->m_unk_8;
        int baseFrame = event->m_unk_4;

        int animationId = animation->GetAnimnationIdFromName(animationName);
        animation->PlayAnimation(animationId, 0);

        if (animation->m_unk_24 <= 0)
            continue;

        int progress = endTime - startTime;
        if (time <= endTime)
            progress = (time < startTime) ? 0 : (time - startTime);

        if (animation->m_unk_14 != 0) {
            float oldSpeed = animation->m_unk_30;
            animation->m_unk_30 = speed;
            if ((0.0f > oldSpeed) != (0.0f > speed))
                animation->m_unk_3C = (animation->m_unk_24 - 1) - animation->m_unk_3C;

            if (animation->m_unk_14 != 0) {
                animation->m_unk_3C =
                    static_cast<int>(static_cast<float>(progress + baseFrame) * __builtin_fabsf(speed))
                    % animation->m_unk_24;
            }
        }

        animation->Update(0);
    }
}

void CCinematicComponent::UpdateObjectPosition(int objectIndex, int time)
{
    CContainerTracksAnimatedObject &animatedObject = m_componentCinematic->m_unk_44[objectIndex];
    int trackCount = static_cast<int>(animatedObject.m_unk_10.size());
    glitch::core::vector3df position(0.0f, 0.0f, 0.0f);
    bool hasPosition = false;

    for (int i = 0; i < trackCount; ++i) {
        CContainerTracksAnimatedPos &track = animatedObject.m_unk_10[i];
        int previousEventIndex = -1;
        int nextEventIndex = -1;
        GetPosEventsForTime(track, time, previousEventIndex, nextEventIndex);
        if (nextEventIndex < 0)
            continue;

        const CContainerTrackPosEvent &nextEvent = track.m_unk_4[nextEventIndex];
        const glitch::core::vector3df &nextPosition =
            *reinterpret_cast<const glitch::core::vector3df *>(&nextEvent.m_unk_0);

        glitch::core::vector3df interpolated;
        if (previousEventIndex >= 0) {
            const CContainerTrackPosEvent &previousEvent = track.m_unk_4[previousEventIndex];
            const glitch::core::vector3df &previousPosition =
                *reinterpret_cast<const glitch::core::vector3df *>(&previousEvent.m_unk_0);
            interpolated = GetInterpolatedPosition(previousPosition, nextPosition,
                                                   previousEvent.m_unk_C, nextEvent.m_unk_C, time);
        } else {
            const glitch::core::vector3df zero(0.0f, 0.0f, 0.0f);
            interpolated = GetInterpolatedPosition(zero, nextPosition, 0, nextEvent.m_unk_C, time);
        }

        position.X += interpolated.X;
        position.Y += interpolated.Y;
        position.Z += interpolated.Z;
        hasPosition = true;
    }

    if (hasPosition) {
        TCinematicObject *cinematicObject = m_unk_14[objectIndex];
        float factor = 1.0f / static_cast<float>(animatedObject.m_unk_10.size());
        position.X = position.X * factor + cinematicObject->m_unk_8;
        position.Y = position.Y * factor + cinematicObject->m_unk_C;
        position.Z = position.Z * factor + cinematicObject->m_unk_10;
        cinematicObject->m_gameObject->SetPosition(position);
    }
}

void CCinematicComponent::UpdateObjectScale(int objectIndex, int time)
{
    CContainerTracksAnimatedObject &animatedObject = m_componentCinematic->m_unk_44[objectIndex];
    int trackCount = static_cast<int>(animatedObject.m_unk_28.size());
    float scaleX = 1.0f;
    float scaleY = 1.0f;
    float scaleZ = 1.0f;
    bool hasScale = false;

    for (int i = 0; i < trackCount; ++i) {
        CContainerTracksAnimatedScale &track = animatedObject.m_unk_28[i];
        int previousEventIndex = -1;
        int nextEventIndex = -1;
        GetScaleEventsForTime(track, time, previousEventIndex, nextEventIndex);
        if (nextEventIndex < 0)
            continue;

        std::vector<CContainerTrackAnimatedScaleEvent> &events = track;
        const CContainerTrackAnimatedScaleEvent &nextEvent = events[nextEventIndex];
        const glitch::core::vector3df &nextPosition =
            *reinterpret_cast<const glitch::core::vector3df *>(&nextEvent.m_unk_0);

        glitch::core::vector3df interpolated;
        if (previousEventIndex >= 0) {
            const CContainerTrackAnimatedScaleEvent &previousEvent =
                events[previousEventIndex];
            const glitch::core::vector3df &previousPosition =
                *reinterpret_cast<const glitch::core::vector3df *>(&previousEvent.m_unk_0);
            interpolated = GetInterpolatedPosition(previousPosition, nextPosition,
                                                   previousEvent.m_unk_C, nextEvent.m_unk_C, time);
        } else {
            const glitch::core::vector3df one(1.0f, 1.0f, 1.0f);
            interpolated = GetInterpolatedPosition(one, nextPosition, 0, nextEvent.m_unk_C, time);
        }

        scaleX *= interpolated.X;
        scaleY *= interpolated.Y;
        scaleZ *= interpolated.Z;
        hasScale = true;
    }

    if (hasScale) {
        TCinematicObject *cinematicObject = m_unk_14[objectIndex];
        glitch::core::vector3df scale(scaleX * cinematicObject->m_unk_14,
                                      scaleY * cinematicObject->m_unk_18,
                                      scaleZ * cinematicObject->m_unk_1C);
        cinematicObject->m_gameObject->SetScale(scale);
    }
}

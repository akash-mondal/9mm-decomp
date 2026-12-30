#include "game/CCinematicComponent.h"
#include "game/CComponentCinematic.h"
#include "game/CGameObject.h"
#include "game/CAnimationComponent.h"
#include "game/TCinematicObject.h"
#include "game/CContainerTracksAnimatedObject.h"
#include "game/CContainerTracksAnimatedRot.h"
#include "game/CContainerTrackRotEvent.h"
#include "game/CContainerTrackCinematicScript.h"
#include "game/CContainerTrackCinematicScriptEvent.h"
#include "game/CContainerTrackAnimatedScript.h"
#include "game/CContainerTrackAnimatedScriptEvent.h"
#include "game/CContainerTrackCinematicCamera.h"
#include "game/TScriptEvent.h"
#include "game/CLevel.h"
#include "game/CGameCamera.h"
#include "game/CCustomCameraSceneNode.h"
#include "game/CLuaScriptManager.h"
#include "game/C9mmSceneManager.h"
#include "glitch/core/quaternion.h"
#include "glitch/core/vector3d.h"
#include "glitch/scene/ICameraSceneNode.h"

extern C9mmSceneManager *g_sceneManager;
extern float g_00474fb0;
extern const glitch::scene::ISceneNode *GetColladaCameraFromVisualScene(
    const glitch::scene::ISceneNode *, const char *);

void CCinematicComponent::UpdateObjectRotation(int objectIndex, int time)
{
    CContainerTracksAnimatedObject &animatedObject =
        m_componentCinematic->m_unk_44[objectIndex];
    const int trackCount = static_cast<int>(animatedObject.m_unk_1C.size());
    glitch::core::quaternion rotation = {0.0f, 0.0f, 0.0f, 1.0f};
    int previousEventIndex = -1;
    int nextEventIndex = -1;
    bool hasRotation = false;

    for (int i = 0; i < trackCount; ++i) {
        CContainerTracksAnimatedRot &track = animatedObject.m_unk_1C[i];
        GetRotEventsForTime(track, time, previousEventIndex, nextEventIndex);
        if (nextEventIndex < 0)
            continue;

        const CContainerTrackRotEvent &nextEvent = track.m_unk_4[nextEventIndex];
        const glitch::core::vector3df &nextRotation =
            *reinterpret_cast<const glitch::core::vector3df *>(&nextEvent.m_unk_4);
        glitch::core::quaternion interpolated = {0.0f, 0.0f, 0.0f, 1.0f};

        if (previousEventIndex >= 0) {
            const CContainerTrackRotEvent &previousEvent =
                track.m_unk_4[previousEventIndex];
            const glitch::core::vector3df &previousRotation =
                *reinterpret_cast<const glitch::core::vector3df *>(&previousEvent.m_unk_4);
            interpolated = GetInterpolatedRotation(
                previousRotation, nextRotation, previousEvent.m_unk_10,
                nextEvent.m_unk_10, time);
        } else {
            const glitch::core::vector3df zero(0.0f, 0.0f, 0.0f);
            interpolated = GetInterpolatedRotation(
                zero, nextRotation, 0, nextEvent.m_unk_10, time);
        }

        if (i == 0)
            rotation = interpolated;
        else
            rotation = interpolated * rotation;
        hasRotation = true;
    }

    if (hasRotation) {
        TCinematicObject *cinematicObject = m_unk_14[objectIndex];
        CGameObject *gameObject = cinematicObject->m_gameObject;
        glitch::core::quaternion finalRotation = rotation * cinematicObject->m_unk_20;
        gameObject->SetRotationQauternion(finalRotation);
    }
}

void CCinematicComponent::UpdateScripts(int time)
{
    const int scriptCount = static_cast<int>(m_unk_24.size());
    for (int i = 0; i < scriptCount; ++i) {
        if (m_unk_24[i].m_unk_4 >= time || m_unk_24[i].m_unk_C)
            continue;

        const int actorId = m_unk_24[i].m_unk_8;
        if (CLuaScriptManager::Singleton == 0)
            printf("assert %s failed(%d) %s\n", "0 != Singleton", 0xa3,
                   "../../src/Gameplay/Core/Scripts/LuaScript.h");
        CLuaScriptManager::Singleton->SetGlobal("CurrentActor", actorId);

        if (CLuaScriptManager::Singleton == 0)
            printf("assert %s failed(%d) %s\n", "0 != Singleton", 0xa3,
                   "../../src/Gameplay/Core/Scripts/LuaScript.h");
        CLuaScriptManager::m_currentObjectPtr = reinterpret_cast<int>(this);
        CLuaScriptManager::m_currentObjectType = -1;

        const int scriptId = m_unk_24[i].m_unk_0;
        if (CLuaScriptManager::Singleton == 0)
            printf("assert %s failed(%d) %s\n", "0 != Singleton", 0xa3,
                   "../../src/Gameplay/Core/Scripts/LuaScript.h");
        CLuaScriptManager::Singleton->StartFunction(scriptId, 0, 0);
        m_unk_24[i].m_unk_C = true;
    }
}

void CCinematicComponent::Enable(bool enable, bool active)
{
    m_unk_D = enable;
    m_unk_35 = active;

    m_gameObject->Enable(enable);
    if (m_gameObject->m_animationComponent != 0)
        m_gameObject->m_animationComponent->Enable(enable);

    const int objectCount = static_cast<int>(m_unk_14.size());
    for (int i = 0; i < objectCount; ++i) {
        CGameObject *object = m_unk_14[i]->m_gameObject;
        if (object == m_gameObject)
            continue;

        object->Enable(enable);
        CAnimationComponent *animation = m_unk_14[i]->m_gameObject->m_animationComponent;
        if (animation != 0)
            animation->Enable(enable);
    }

    if (!m_unk_35)
        return;
    if (!m_unk_D) {
        EndCinematic();
        return;
    }

    if (!m_unk_34) {
        if (static_cast<int>(m_componentCinematic->m_unk_38.size()) > 0) {
            CLevel::GetLevel();
        } else {
            const glitch::scene::ISceneNode *cameraNode =
                GetColladaCameraFromVisualScene(m_gameObject->GetSceneNode(), 0);
            CCustomCameraSceneNode *camera = const_cast<CCustomCameraSceneNode *>(
                static_cast<const CCustomCameraSceneNode *>(cameraNode));
            if (camera != 0) {
                CLevel::GetLevel()->m_gameCamera->InitCamera(camera);
                camera->m_unk_380 = false;
                g_sceneManager->setActiveCamera(camera);
            }
        }
    }

    if (g_00474fb0 <= m_componentCinematic->m_unk_C)
        m_unk_30 = 0;
    else
        m_unk_30 = m_componentCinematic->m_unk_4;

    if (!m_unk_34) {
        const float duration = static_cast<float>(m_componentCinematic->m_unk_12);
        const glitch::core::vector3df target(0.0f, 0.0f, 0.0f);
        CLevel::GetLevel()->StartCinematic(target, duration, true);
    }
}

void CCinematicComponent::Load(CMemoryStream *stream)
{
    if (stream != 0) {
        m_componentCinematic = new CComponentCinematic;
        m_componentCinematic->Load(stream);
    } else {
        m_componentCinematic = static_cast<CComponentCinematic *>(m_unk_8);
    }

    if (m_componentCinematic == 0) {
        printf("assert %s failed(%d) %s\n", "m_pLocalTemplate", 0x5f,
               "/Developer/Gameloft/9mm/trunk/prj/MacOsx/../../src/Gameplay/Core/Components/Cinematics/CinematicComponent.cpp");
    }

    volatile int cinematicScriptTrackCount =
        static_cast<int>(m_componentCinematic->m_unk_2C.size());
    for (int trackIndex = 0; trackIndex < cinematicScriptTrackCount; ++trackIndex) {
        CContainerTrackCinematicScript &track = m_componentCinematic->m_unk_2C[trackIndex];
        for (unsigned int eventIndex = 0;; ++eventIndex) {
            volatile int eventCount = static_cast<int>(track.m_unk_0.size());
            if (eventIndex >= static_cast<unsigned int>(eventCount))
                break;

            CContainerTrackCinematicScriptEvent &event = track.m_unk_0[eventIndex];
            const char *script = event.m_unk_8.c_str();
            const int scriptLength = static_cast<int>(event.m_unk_8.length());
            if (CLuaScriptManager::Singleton == 0)
                printf("assert %s failed(%d) %s\n", "0 != Singleton", 0xa3,
                       "../../src/Gameplay/Core/Scripts/LuaScript.h");
            CLuaScriptManager::Singleton->LoadFromBuffer(script, scriptLength, "trigger", true);

            char scriptName[128];
            sprintf(scriptName, "Obj%d_%d_%d_OnScriptEvent",
                    m_gameObject->m_unk_54, trackIndex, eventIndex);
            if (CLuaScriptManager::Singleton == 0)
                printf("assert %s failed(%d) %s\n", "0 != Singleton", 0xa3,
                       "../../src/Gameplay/Core/Scripts/LuaScript.h");

            TScriptEvent scriptEvent;
            scriptEvent.m_unk_0 = CLuaScriptManager::Singleton->GetFuncRef(scriptName);
            scriptEvent.m_unk_4 = event.m_unk_0;
            scriptEvent.m_unk_8 = -1;
            scriptEvent.m_unk_C = false;
            m_unk_24.push_back(scriptEvent);
        }
    }

    volatile int animatedObjectCount =
        static_cast<int>(m_componentCinematic->m_unk_44.size());
    for (int objectIndex = 0; objectIndex < animatedObjectCount; ++objectIndex) {
        CContainerTracksAnimatedObject &animatedObject =
            m_componentCinematic->m_unk_44[objectIndex];
        for (unsigned int trackIndex = 0;; ++trackIndex) {
            volatile int trackCount =
                static_cast<int>(animatedObject.m_unk_34.size());
            if (trackIndex >= static_cast<unsigned int>(trackCount))
                break;

            CContainerTrackAnimatedScript &track = animatedObject.m_unk_34[trackIndex];
            for (unsigned int eventIndex = 0;; ++eventIndex) {
                volatile int eventCount = static_cast<int>(track.m_unk_0.size());
                if (eventIndex >= static_cast<unsigned int>(eventCount))
                    break;

                CContainerTrackAnimatedScriptEvent &event = track.m_unk_0[eventIndex];
                const char *script = event.m_unk_8.c_str();
                const int scriptLength = static_cast<int>(event.m_unk_8.length());
                if (CLuaScriptManager::Singleton == 0)
                    printf("assert %s failed(%d) %s\n", "0 != Singleton", 0xa3,
                           "../../src/Gameplay/Core/Scripts/LuaScript.h");
                CLuaScriptManager::Singleton->LoadFromBuffer(
                    script, scriptLength, "trigger", true);

                char scriptName[128];
                sprintf(scriptName, "Obj%d_%d_%d_%d_OnScriptEvent",
                        m_gameObject->m_unk_54, objectIndex, trackIndex, eventIndex);
                if (CLuaScriptManager::Singleton == 0)
                    printf("assert %s failed(%d) %s\n", "0 != Singleton", 0xa3,
                           "../../src/Gameplay/Core/Scripts/LuaScript.h");

                TScriptEvent scriptEvent;
                scriptEvent.m_unk_0 = CLuaScriptManager::Singleton->GetFuncRef(scriptName);
                scriptEvent.m_unk_4 = event.m_unk_0;
                scriptEvent.m_unk_C = false;
                scriptEvent.m_unk_8 = m_componentCinematic->m_unk_44[objectIndex].m_unk_0;
                m_unk_24.push_back(scriptEvent);
            }
        }
    }
}

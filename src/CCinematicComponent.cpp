#include "game/CMotionComponent.h"
#include "glitch/core/SSharedString.h"
#include "glitch/ps/PSConstants.h"
#include "game/C9mmSceneManager.h"
#include "game/CAnimationComponent.h"
#include "game/CCinematicComponent.h"
#include "game/CComponentCinematic.h"
#include "game/CContainerTrackAnimatedEvent.h"
#include "game/CContainerTrackAnimatedScaleEvent.h"
#include "game/CContainerTrackAnimatedScript.h"
#include "game/CContainerTrackAnimatedScriptEvent.h"
#include "game/CContainerTrackAnimatedSound.h"
#include "game/CContainerTrackAnimatedSoundEvent.h"
#include "game/CContainerTrackCinematicCamera.h"
#include "game/CContainerTrackCinematicCameraEvent.h"
#include "game/CContainerTrackCinematicGameEvent.h"
#include "game/CContainerTrackCinematicScript.h"
#include "game/CContainerTrackCinematicScriptEvent.h"
#include "game/CContainerTrackCinematicSound.h"
#include "game/CContainerTrackCinematicSoundEvent.h"
#include "game/CContainerTrackPosEvent.h"
#include "game/CContainerTrackRotEvent.h"
#include "game/CContainerTracksAnimatedObject.h"
#include "game/CContainerTracksAnimatedPos.h"
#include "game/CContainerTracksAnimatedRot.h"
#include "game/CContainerTracksAnimatedScale.h"
#include "game/CContainerTracksGame.h"
#include "game/CCustomCameraSceneNode.h"
#include "game/CGameCamera.h"
#include "game/CGameObject.h"
#include "game/CLevel.h"
#include "game/CLuaScriptManager.h"
#include "game/CMemoryStream.h"
#include "game/CZone.h"
#include "game/CZonesManager.h"
#include "game/TCinematicObject.h"
#include "game/TScriptEvent.h"
#include "glitch/core/CMatrix4.h"
#include "glitch/core/irrMath.h"
#include "glitch/core/quaternion.h"
#include "glitch/scene/ICameraSceneNode.h"

extern C9mmSceneManager *g_sceneManager;

const glitch::scene::ISceneNode *GetColladaCameraFromVisualScene(const glitch::scene::ISceneNode *node, const char *name);

#define CINEMATIC_COMPONENT_FILE "/Developer/Gameloft/9mm/trunk/prj/MacOsx/../../src/Gameplay/Core/Components/Cinematics/CinematicComponent.cpp"

static const int NO_EVENT = -1;
static const int MAX_EVENT_TIME = 99999;
static const int NOT_PLAYING = -1;
static const int NO_ACTOR = -1;

static inline void ResetScripts(std::vector<TScriptEvent> &scripts)
{
    const int count = scripts.size();
    for (int i = 0; i != count; ++i)
        scripts[i].m_unk_C = false;
}

CCinematicComponent::CCinematicComponent(CGameObject *gameObject)
    : IComponent(gameObject)
    , m_sceneNode(NULL)
    , m_unk_34(true)
    , m_unk_35(true)
{
}

CCinematicComponent::~CCinematicComponent()
{
    if (m_componentCinematic && m_componentCinematic != m_unk_8)
        delete m_componentCinematic;

    const int count = m_unk_14.size();
    for (int i = 0; i != count; ++i) {
        if (m_unk_14[i]) {
            delete m_unk_14[i];
            m_unk_14[i] = NULL;
        }
    }
    m_unk_14.clear();
    m_unk_24.clear();
}

int CCinematicComponent::GetType() const
{
    return 0x29;
}

void CCinematicComponent::Load(CMemoryStream *stream)
{
    if (stream) {
        m_componentCinematic = new CComponentCinematic();
        m_componentCinematic->Load(stream);
    } else {
        m_componentCinematic = static_cast<CComponentCinematic *>(m_unk_8);
    }
    if (!m_componentCinematic)
        printf("assert %s failed(%d) %s\n", "m_pLocalTemplate", 95, CINEMATIC_COMPONENT_FILE);

    CContainerTracksAnimatedObject *object;
    const int trackCount = m_componentCinematic->m_unk_2C.size();
    for (int i = 0; i < trackCount; ++i) {
        CContainerTrackCinematicScript &track = m_componentCinematic->m_unk_2C[i];
        for (unsigned int j = 0; j < track.m_unk_0.size(); ++j) {
            const char *script = track.m_unk_0[j].m_unk_8.c_str();
            const int length = track.m_unk_0[j].m_unk_8.size();
            CLuaScriptManager::GetInstance()->LoadFromBuffer(script, length, "trigger", true);
            char functionName[128];
            sprintf(functionName, "Obj%d_%d_%d_OnScriptEvent", m_gameObject->m_unk_54, i, j);
            TScriptEvent event;
            event.m_unk_0 = CLuaScriptManager::GetInstance()->GetFuncRef(functionName);
            event.m_unk_4 = track.m_unk_0[j].m_unk_0;
            event.m_unk_C = false;
            event.m_unk_8 = NO_ACTOR;
            m_unk_24.push_back(event);
        }
    }

    const int objectCount = m_componentCinematic->m_unk_44.size();
    for (int i = 0; i < objectCount; ++i) {
        object = &m_componentCinematic->m_unk_44[i];
        for (unsigned int j = 0; j < object->m_unk_34.size(); ++j) {
            CContainerTrackAnimatedScript &track = object->m_unk_34[j];
            for (unsigned int k = 0; k < track.m_unk_0.size(); ++k) {
                const char *script = track.m_unk_0[k].m_unk_8.c_str();
                const int length = track.m_unk_0[k].m_unk_8.size();
                CLuaScriptManager::GetInstance()->LoadFromBuffer(script, length, "trigger", true);
                char functionName[128];
                sprintf(functionName, "Obj%d_%d_%d_%d_OnScriptEvent", m_gameObject->m_unk_54, i, j, k);
                TScriptEvent event;
                event.m_unk_0 = CLuaScriptManager::GetInstance()->GetFuncRef(functionName);
                event.m_unk_4 = track.m_unk_0[k].m_unk_0;
                event.m_unk_C = false;
                event.m_unk_8 = m_componentCinematic->m_unk_44[i].m_unk_0;
                m_unk_24.push_back(event);
            }
        }
    }
}

void CCinematicComponent::Init()
{
    CreateAnimatedObjectsArray();
    m_gameObject->m_animationComponent->m_unk_1D8.AddComponent(this);
    m_gameObject->m_animationComponent->m_unk_170.RemoveComponent(this);
    ReInit();
}

void CCinematicComponent::ReInit()
{
    m_unk_34 = m_componentCinematic->m_unk_11;
    Enable(m_componentCinematic->m_unk_10, m_componentCinematic->m_unk_10);
    if (m_componentCinematic->m_unk_10) {
        ResetScripts(m_unk_24);
        m_unk_34 = true;
    }
}

void CCinematicComponent::ResetComponent()
{
}

void CCinematicComponent::OnEvent(int event, const void *data)
{
    m_gameObject->IsVisible();
}

void CCinematicComponent::CreateAnimatedObjectsArray()
{
    if (static_cast<int>(m_unk_14.size()) != 0)
        return;

    const int count = m_componentCinematic->m_unk_44.size();
    for (int i = 0; i != count; ++i) {
        const int objectId = m_componentCinematic->m_unk_44[i].m_unk_0;
        CGameObject *gameObject = CZonesManager::GetInstance()->FindObject(objectId);
        if (!gameObject)
            printf("assert %s failed(%d) %s\n", "pObject", 370, CINEMATIC_COMPONENT_FILE);
        TCinematicObject *object = new TCinematicObject();
        object->m_gameObject = gameObject;
        object->m_unk_8 = gameObject->m_unk_58;
        object->m_unk_14 = gameObject->m_scale;
        gameObject->GetQuaternionRotation(object->m_unk_20);
        object->m_unk_4 = false;
        m_unk_14.push_back(object);
    }

    if (static_cast<int>(m_unk_14.size()) != 0) {
        const glitch::scene::ISceneNode *node = m_unk_14[0]->m_gameObject->GetSceneNode();
        if (node)
            m_sceneNode = GetColladaCameraFromVisualScene(node, NULL);
    }
}

void CCinematicComponent::Enable(bool enable, bool active)
{
    m_unk_D = enable;
    m_unk_35 = active;

    m_gameObject->Enable(enable);
    if (m_gameObject->m_animationComponent)
        m_gameObject->m_animationComponent->Enable(enable);

    const int count = m_unk_14.size();
    for (int i = 0; i != count; ++i) {
        if (m_unk_14[i]->m_gameObject != m_gameObject) {
            m_unk_14[i]->m_gameObject->Enable(enable);
            if (m_unk_14[i]->m_gameObject->m_animationComponent)
                m_unk_14[i]->m_gameObject->m_animationComponent->Enable(enable);
        }
    }

    if (!m_unk_35)
        return;
    if (m_unk_D) {
        if (!m_unk_34) {
            if (static_cast<int>(m_componentCinematic->m_unk_38.size()) > 0) {
                CLevel::GetLevel();
            } else {
                CCustomCameraSceneNode *camera = const_cast<CCustomCameraSceneNode *>(static_cast<const CCustomCameraSceneNode *>(GetColladaCameraFromVisualScene(m_gameObject->GetSceneNode(), NULL)));
                if (camera) {
                    CLevel::GetLevel()->m_gameCamera->InitCamera(camera);
                    camera->m_unk_380 = false;
                    g_sceneManager->setActiveCamera(camera);
                }
            }
        }
        if (m_componentCinematic->m_unk_C >= 0.0f)
            m_unk_30 = 0;
        else
            m_unk_30 = m_componentCinematic->m_unk_4;
        if (!m_unk_34) {
            const float duration = m_componentCinematic->m_unk_12;
            CLevel::GetLevel()->StartCinematic(glitch::core::vector3df(0.0f, 0.0f, 0.0f), duration, true);
        }
    } else {
        EndCinematic();
    }
}

void CCinematicComponent::EndCinematic()
{
    m_unk_30 = NOT_PLAYING;
    m_unk_D = false;
    CGameCamera *camera = CLevel::GetLevel()->m_gameCamera;
    if (!m_unk_34 && camera) {
        camera->SwitchToPlayerCamera();
        CZone *zone = camera->m_unk_210->m_unk_CC;
        CZonesManager::GetInstance()->TeleportInZone(zone);
        CLevel::GetLevel()->m_gameCamera->ActivateFromCurrentCamera();
    }

    const int count = m_unk_14.size();
    for (int i = 0; i != count; ++i) {
        m_unk_14[i]->m_gameObject->Enable(false);
        m_unk_14[i]->m_gameObject->m_animationComponent->Enable(false);
    }
    ResetScripts(m_unk_24);
    if (!m_unk_34) {
        CLevel::GetLevel()->EndCinematic(true);
        m_unk_34 = true;
    }
}

void CCinematicComponent::Update(int elapsed)
{
    if (!m_unk_35 || m_unk_30 < 0)
        return;

    const float speed = m_componentCinematic->m_unk_C;
    m_unk_30 += static_cast<int>(elapsed * speed);
    UpdateScripts(m_unk_30);
    int pos = m_unk_30;

    if (speed > 0.0f) {
        if (pos >= m_componentCinematic->m_unk_4) {
            if (m_componentCinematic->m_unk_8) {
                ResetScripts(m_unk_24);
                do {
                    m_unk_30 -= m_componentCinematic->m_unk_4;
                } while (m_unk_30 >= m_componentCinematic->m_unk_4);
            } else {
                EndCinematic();
                return;
            }
        }
    } else if (pos < 0) {
        if (m_componentCinematic->m_unk_8) {
            ResetScripts(m_unk_24);
            do {
                m_unk_30 += m_componentCinematic->m_unk_4;
            } while (m_unk_30 < 0);
        } else {
            EndCinematic();
            return;
        }
    }
    UpdateAnimations(m_unk_30);
    UpdateCamera(m_unk_30);
    UpdateObjects(m_unk_30);
}

void CCinematicComponent::UpdateScripts(int time)
{
    const int count = m_unk_24.size();
    for (int i = 0; i < count; ++i) {
        if (m_unk_24[i].m_unk_4 < time && !m_unk_24[i].m_unk_C) {
            const int actor = m_unk_24[i].m_unk_8;
            CLuaScriptManager::GetInstance()->SetGlobal("CurrentActor", actor);
            CLuaScriptManager::GetInstance();
            CLuaScriptManager::m_currentObjectPtr = reinterpret_cast<int>(this);
            CLuaScriptManager::m_currentObjectType = -1;
            const int function = m_unk_24[i].m_unk_0;
            CLuaScriptManager::GetInstance()->StartFunction(function, 0, NULL);
            m_unk_24[i].m_unk_C = true;
        }
    }
}

void CCinematicComponent::UpdateObjects(int time)
{
    const int count = m_unk_14.size();
    for (int i = 0; i != count; ++i) {
        UpdateObjectPosition(i, time);
        UpdateObjectRotation(i, time);
        UpdateObjectScale(i, time);
    }
}

void CCinematicComponent::UpdateAnimations(int time)
{
    const int count = m_unk_14.size();
    for (int i = 0; i != count; ++i) {
        CAnimationComponent *animation = m_unk_14[i]->m_gameObject->m_animationComponent;
        if (!animation)
            continue;
        const CContainerTrackAnimatedEvent *event = GetLeftTrackEvent(m_componentCinematic->m_unk_44[i], time);
        if (event && !event->m_unk_0.empty()) {
            const int start = event->m_unk_C;
            const int end = event->m_unk_10;
            const float speed = event->m_unk_8;
            const int offset = event->m_unk_4;
            animation->PlayAnimation(animation->GetAnimnationIdFromName(event->m_unk_0.c_str()), 0);
            const int length = animation->m_controllers[0].m_unk_24;
            if (length > 0) {
                int position = 0;
                if (time >= start && time <= end)
                    position = time - start;
                if (time > end)
                    position = end - start;
                const float &absoluteSpeed = speed < 0.0f ? -speed : speed;
                animation->SetSpeed(speed);
                if (animation->m_unk_14)
                    animation->m_controllers[0].m_unk_3C = static_cast<int>((position + offset) * absoluteSpeed) % length;
                animation->Update(0);
            }
        }
    }
}

void CCinematicComponent::UpdateCamera(int time)
{
    if (m_unk_34 || m_sceneNode)
        return;
    if (static_cast<int>(m_componentCinematic->m_unk_38.size()) == 0)
        return;

    CContainerTrackCinematicCamera &track = m_componentCinematic->m_unk_38[0];
    glitch::core::vector3df position = m_gameObject->m_unk_58;
    glitch::core::vector3df target = m_gameObject->m_unk_58;
    int previous = NO_EVENT;
    int next = NO_EVENT;
    GetCamEventsForTime(track, time, previous, next);
    if (next < 0)
        return;

    const CContainerTrackCinematicCameraEvent &nextEvent = static_cast<std::vector<CContainerTrackCinematicCameraEvent> &>(track)[next];
    if (previous >= 0) {
        const CContainerTrackCinematicCameraEvent &previousEvent = static_cast<std::vector<CContainerTrackCinematicCameraEvent> &>(track)[previous];
        position += GetInterpolatedPosition(previousEvent.m_unk_8, nextEvent.m_unk_8, previousEvent.m_unk_0, nextEvent.m_unk_0, time);
        target += GetInterpolatedPosition(previousEvent.m_unk_14, nextEvent.m_unk_14, previousEvent.m_unk_0, nextEvent.m_unk_0, time);
    } else {
        position += GetInterpolatedPosition(glitch::core::vector3df(0.0f, 0.0f, 0.0f), nextEvent.m_unk_8, 0, nextEvent.m_unk_0, time);
        target += GetInterpolatedPosition(glitch::core::vector3df(0.0f, 0.0f, 0.0f), nextEvent.m_unk_14, 0, nextEvent.m_unk_0, time);
    }

    CGameCamera *camera = CLevel::GetLevel()->m_gameCamera;
    camera->SetPosition(position);
    camera->m_unk_20C->setTarget(target);
}

void CCinematicComponent::UpdateObjectPosition(int index, int time)
{
    CContainerTracksAnimatedObject &object = m_componentCinematic->m_unk_44[index];
    glitch::core::vector3df position(0.0f, 0.0f, 0.0f);
    int previous = NO_EVENT;
    int next = NO_EVENT;
    const int count = object.m_unk_10.size();
    bool isAnimated = false;
    for (int i = 0; i < count; ++i) {
        GetPosEventsForTime(object.m_unk_10[i], time, previous, next);
        if (next < 0)
            continue;
        const CContainerTrackPosEvent &nextEvent = object.m_unk_10[i].m_unk_4[next];
        if (previous >= 0) {
            const CContainerTrackPosEvent &previousEvent = object.m_unk_10[i].m_unk_4[previous];
            position += GetInterpolatedPosition(previousEvent.m_unk_0, nextEvent.m_unk_0, previousEvent.m_unk_C, nextEvent.m_unk_C, time);
        } else {
            position += GetInterpolatedPosition(glitch::core::vector3df(0.0f, 0.0f, 0.0f), nextEvent.m_unk_0, 0, nextEvent.m_unk_C, time);
        }
        isAnimated = true;
    }

    if (isAnimated) {
        CGameObject *gameObject = m_unk_14[index]->m_gameObject;
        position /= object.m_unk_10.size();
        position += m_unk_14[index]->m_unk_8;
        gameObject->SetPosition(position);
    }
}

void CCinematicComponent::UpdateObjectRotation(int index, int time)
{
    CContainerTracksAnimatedObject &object = m_componentCinematic->m_unk_44[index];
    glitch::core::quaternion rotation;
    int previous = NO_EVENT;
    int next = NO_EVENT;
    const int count = object.m_unk_1C.size();
    bool isAnimated = false;
    for (int i = 0; i < count; ++i) {
        GetRotEventsForTime(object.m_unk_1C[i], time, previous, next);
        if (next < 0)
            continue;
        const CContainerTrackRotEvent &nextEvent = object.m_unk_1C[i].m_unk_4[next];
        glitch::core::quaternion trackRotation;
        if (previous >= 0) {
            const CContainerTrackRotEvent &previousEvent = object.m_unk_1C[i].m_unk_4[previous];
            trackRotation = GetInterpolatedRotation(previousEvent.m_unk_4, nextEvent.m_unk_4, previousEvent.m_unk_10, nextEvent.m_unk_10, time);
        } else {
            trackRotation = GetInterpolatedRotation(glitch::core::vector3df(0.0f, 0.0f, 0.0f), nextEvent.m_unk_4, 0, nextEvent.m_unk_10, time);
        }
        if (i != 0)
            rotation = trackRotation * rotation;
        else
            rotation = trackRotation;
        isAnimated = true;
    }

    if (isAnimated) {
        CGameObject *gameObject = m_unk_14[index]->m_gameObject;
        const glitch::core::quaternion initialRotation = m_unk_14[index]->m_unk_20;
        gameObject->SetRotationQauternion(rotation * initialRotation);
    }
}

void CCinematicComponent::UpdateObjectScale(int index, int time)
{
    CContainerTracksAnimatedObject &object = m_componentCinematic->m_unk_44[index];
    int previous = NO_EVENT;
    int next = NO_EVENT;
    glitch::core::vector3df scale(1.0f, 1.0f, 1.0f);
    const int count = object.m_unk_28.size();
    bool isAnimated = false;
    for (int i = 0; i < count; ++i) {
        GetScaleEventsForTime(object.m_unk_28[i], time, previous, next);
        if (next < 0)
            continue;
        const CContainerTrackAnimatedScaleEvent &nextEvent = static_cast<std::vector<CContainerTrackAnimatedScaleEvent> &>(object.m_unk_28[i])[next];
        if (previous >= 0) {
            const CContainerTrackAnimatedScaleEvent &previousEvent = static_cast<std::vector<CContainerTrackAnimatedScaleEvent> &>(object.m_unk_28[i])[previous];
            scale *= GetInterpolatedPosition(previousEvent.m_unk_0, nextEvent.m_unk_0, previousEvent.m_unk_C, nextEvent.m_unk_C, time);
        } else {
            scale *= GetInterpolatedPosition(glitch::core::vector3df(1.0f, 1.0f, 1.0f), nextEvent.m_unk_0, 0, nextEvent.m_unk_C, time);
        }
        isAnimated = true;
    }

    if (isAnimated) {
        CGameObject *gameObject = m_unk_14[index]->m_gameObject;
        gameObject->SetScale(scale * m_unk_14[index]->m_unk_14);
    }
}

glitch::core::vector3df CCinematicComponent::GetInterpolatedPosition(const glitch::core::vector3df &from, const glitch::core::vector3df &to, int startTime, int endTime, int time)
{
    time = std::min(endTime, std::max(time, startTime));
    if (startTime == endTime)
        return from;
    return from + (to - from) * (static_cast<float>(time - startTime) / static_cast<float>(endTime - startTime));
}

static inline glitch::core::vector3df DegreesToRadiansVec(const glitch::core::vector3df &v)
{
    return v * glitch::core::DEGTORAD;
}

glitch::core::quaternion CCinematicComponent::GetInterpolatedRotation(const glitch::core::vector3df &from, const glitch::core::vector3df &to, int startTime, int endTime, int time)
{
    time = std::min(endTime, std::max(time, startTime));
    if (startTime == endTime) {
        glitch::core::matrix4 matrix(glitch::core::matrix4::E_CONSTRUCTOR_2);
        matrix.setRotationDegrees(from);
        return glitch::core::quaternion(matrix);
    }

    {
    const float ratio = static_cast<float>(time - startTime) / static_cast<float>(endTime - startTime);
    glitch::core::matrix4 fromMatrix(glitch::core::matrix4::E_CONSTRUCTOR_2);
    fromMatrix.setRotationDegrees(from);
    glitch::core::quaternion fromRotation(fromMatrix);
    glitch::core::matrix4 toMatrix(glitch::core::matrix4::E_CONSTRUCTOR_2);
    toMatrix.setRotationDegrees(to);
    glitch::core::quaternion toRotation(toMatrix);
    glitch::core::quaternion rotation;
    rotation.slerp(fromRotation, toRotation, ratio);
    return rotation;
    }
}

CContainerTrackAnimatedEvent *CCinematicComponent::GetLeftTrackEvent(CContainerTracksAnimatedObject &object, int time)
{
    int lastTime = -1;
    const int count = object.m_unk_4.size();
    unsigned int i = 0;
    int index = NO_EVENT;
    for (; i != count; ++i) {
        const int start = object.m_unk_4[i].m_unk_C;
        const int end = object.m_unk_4[i].m_unk_10;
        if (end <= time) {
            if (lastTime <= end) {
                index = i;
                lastTime = end;
            }
        } else if (start <= time) {
            if (lastTime <= start) {
                index = i;
                lastTime = start;
            }
        }
    }
    return index < 0 ? NULL : &object.m_unk_4[index];
}

void CCinematicComponent::GetPosEventsForTime(CContainerTracksAnimatedPos &track, int time, int &previous, int &next)
{
    previous = NO_EVENT;
    next = NO_EVENT;
    int previousTime = -1;
    int nextTime = MAX_EVENT_TIME;
    const int count = track.m_unk_4.size();
    for (int i = 0; i != count; ++i) {
        const int eventTime = track.m_unk_4[i].m_unk_C;
        if (eventTime <= time && eventTime > previousTime) {
            previous = i;
            previousTime = eventTime;
        }
        if (eventTime >= time && eventTime < nextTime) {
            next = i;
            nextTime = eventTime;
        }
    }
    if (next < 0)
        next = previous;
}

void CCinematicComponent::GetRotEventsForTime(CContainerTracksAnimatedRot &track, int time, int &previous, int &next)
{
    previous = NO_EVENT;
    next = NO_EVENT;
    const int count = track.m_unk_4.size();
    int previousTime = -1;
    int nextTime = MAX_EVENT_TIME;
    for (int i = 0; i != count; ++i) {
        const int eventTime = track.m_unk_4[i].m_unk_10;
        if (eventTime <= time && eventTime > previousTime) {
            previous = i;
            previousTime = eventTime;
        }
        if (eventTime >= time && eventTime < nextTime) {
            next = i;
            nextTime = eventTime;
        }
    }
    if (next < 0)
        next = previous;
}

void CCinematicComponent::GetScaleEventsForTime(CContainerTracksAnimatedScale &track, int time, int &previous, int &next)
{
    previous = NO_EVENT;
    next = NO_EVENT;
    const int count = static_cast<std::vector<CContainerTrackAnimatedScaleEvent> &>(track).size();
    int previousTime = -1;
    int nextTime = MAX_EVENT_TIME;
    for (int i = 0; i != count; ++i) {
        const int eventTime = static_cast<std::vector<CContainerTrackAnimatedScaleEvent> &>(track)[i].m_unk_C;
        if (eventTime <= time && eventTime > previousTime) {
            previous = i;
            previousTime = eventTime;
        }
        if (eventTime >= time && eventTime < nextTime) {
            next = i;
            nextTime = eventTime;
        }
    }
    if (next < 0)
        next = previous;
}

void CCinematicComponent::GetCamEventsForTime(CContainerTrackCinematicCamera &track, int time, int &previous, int &next)
{
    previous = NO_EVENT;
    next = NO_EVENT;
    const int count = static_cast<std::vector<CContainerTrackCinematicCameraEvent> &>(track).size();
    int previousTime = -1;
    int nextTime = MAX_EVENT_TIME;
    for (int i = 0; i != count; ++i) {
        const int eventTime = static_cast<std::vector<CContainerTrackCinematicCameraEvent> &>(track)[i].m_unk_0;
        if (eventTime <= time && eventTime > previousTime) {
            previous = i;
            previousTime = eventTime;
        }
        if (eventTime >= time && eventTime < nextTime) {
            next = i;
            nextTime = eventTime;
        }
    }
    if (next < 0)
        next = previous;
}

// The tracks of a cinematic: in headers of the original, only used here.

void CContainerTrackCinematicGameEvent::Load(CMemoryStream *memoryStream)
{
    m_unk_0 = memoryStream->ReadInt();
    m_unk_4 = memoryStream->ReadInt();
    m_unk_8 = memoryStream->ReadInt();
    m_unk_C = memoryStream->ReadInt();
}

void CContainerTrackCinematicSoundEvent::Load(CMemoryStream* stream)
{
    m_unk_0 = stream->ReadInt();
    m_unk_4 = stream->ReadInt();
    stream->ReadString(m_unk_8);
    m_unk_C = stream->ReadChar() != '\0';
}

void CContainerTrackCinematicSound::Load(CMemoryStream* stream)
{
    const int count = stream->ReadInt();
    m_unk_0.clear();
    for (int i = 0; i < count; ++i) {
        m_unk_0.push_back(CContainerTrackCinematicSoundEvent());
        m_unk_0.back().Load(stream);
    }
}

void CContainerTrackCinematicScriptEvent::Load(CMemoryStream *memoryStream)
{
    m_unk_0 = memoryStream->ReadInt();
    m_unk_4 = memoryStream->ReadInt();
    memoryStream->ReadString(m_unk_8);
}

void CContainerTrackCinematicCameraEvent::Load(CMemoryStream *memoryStream)
{
    m_unk_0 = memoryStream->ReadInt();
    m_unk_4 = memoryStream->ReadInt();
    m_unk_8.X = memoryStream->ReadFloat();
    m_unk_8.Y = memoryStream->ReadFloat();
    m_unk_8.Z = memoryStream->ReadFloat();
    m_unk_14.X = memoryStream->ReadFloat();
    m_unk_14.Y = memoryStream->ReadFloat();
    m_unk_14.Z = memoryStream->ReadFloat();
}

CContainerTrackCinematicCamera& CContainerTrackCinematicCamera::operator=(
    const CContainerTrackCinematicCamera& other)
{
    glitch::core::stringc::operator=(other);
    std::vector<CContainerTrackCinematicCameraEvent>::operator=(other);
    return *this;
}

void CContainerTrackCinematicCamera::Load(CMemoryStream *stream)
{
    stream->ReadString(*this);
    const int count = stream->ReadInt();
    typedef std::vector<CContainerTrackCinematicCameraEvent> EventList;
    EventList::clear();
    for (int i = 0; i < count; ++i) {
        EventList::push_back(CContainerTrackCinematicCameraEvent());
        EventList::back().Load(stream);
    }
}

CContainerTrackCinematicCamera::CContainerTrackCinematicCamera(
    const CContainerTrackCinematicCamera& other)
    : glitch::core::stringc(other),
      std::vector<CContainerTrackCinematicCameraEvent>(other)
{
}

CContainerTrackCinematicCamera::CContainerTrackCinematicCamera()
{
}

void CContainerTrackPosEvent::Load(CMemoryStream *stream)
{
    m_unk_0.X = stream->ReadFloat();
    m_unk_0.Y = stream->ReadFloat();
    m_unk_0.Z = stream->ReadFloat();
    m_unk_C = stream->ReadInt();
    m_unk_10 = stream->ReadInt();
}

DEFINED_IN_HEADER(CContainerTracksAnimatedPos::~CContainerTracksAnimatedPos() throw()
{
})

CContainerTracksAnimatedPos& CContainerTracksAnimatedPos::operator=(
    const CContainerTracksAnimatedPos& other)
{
    m_unk_0 = other.m_unk_0;
    m_unk_4 = other.m_unk_4;
    return *this;
}

void CContainerTracksAnimatedPos::Load(CMemoryStream* stream)
{
    stream->ReadString(m_unk_0);
    int eventCount = stream->ReadInt();
    m_unk_4.clear();

    for (int i = 0; i < eventCount; ++i)
    {
        m_unk_4.push_back(CContainerTrackPosEvent());
        m_unk_4.back().Load(stream);
    }
}

CContainerTracksAnimatedPos::CContainerTracksAnimatedPos()
{
}

CContainerTracksAnimatedPos::CContainerTracksAnimatedPos(
    const CContainerTracksAnimatedPos& other)
    : m_unk_0(other.m_unk_0), m_unk_4(other.m_unk_4)
{
}

CContainerTracksAnimatedRot::CContainerTracksAnimatedRot()
{
}

DEFINED_IN_HEADER(CContainerTracksAnimatedRot::~CContainerTracksAnimatedRot() throw()
{
})

void CContainerTracksAnimatedRot::Load(CMemoryStream *stream)
{
    stream->ReadString(m_unk_0);
    const int count = stream->ReadInt();
    m_unk_4.clear();
    for (int i = 0; i < count; ++i) {
        m_unk_4.push_back(CContainerTrackRotEvent());
        m_unk_4.back().Load(stream);
    }
}

CContainerTracksAnimatedRot::CContainerTracksAnimatedRot(const CContainerTracksAnimatedRot &other)
    : m_unk_0(other.m_unk_0), m_unk_4(other.m_unk_4)
{
}

CContainerTracksAnimatedRot &CContainerTracksAnimatedRot::operator=(const CContainerTracksAnimatedRot &other)
{
    m_unk_0 = other.m_unk_0;
    m_unk_4 = other.m_unk_4;
    return *this;
}

void CContainerTrackAnimatedScaleEvent::Load(CMemoryStream *memoryStream)
{
    m_unk_0.X = memoryStream->ReadFloat();
    m_unk_0.Y = memoryStream->ReadFloat();
    m_unk_0.Z = memoryStream->ReadFloat();
    m_unk_C = memoryStream->ReadInt();
    m_unk_10 = memoryStream->ReadInt();
}

CContainerTracksAnimatedScale::CContainerTracksAnimatedScale()
{
}

CContainerTracksAnimatedScale::CContainerTracksAnimatedScale(
    const CContainerTracksAnimatedScale& other)
    : glitch::core::stringc(other),
      std::vector<CContainerTrackAnimatedScaleEvent>(other)
{
}

DEFINED_IN_HEADER(CContainerTracksAnimatedScale::~CContainerTracksAnimatedScale() throw()
{
})

CContainerTracksAnimatedScale& CContainerTracksAnimatedScale::operator=(
    const CContainerTracksAnimatedScale& other)
{
    glitch::core::stringc::operator=(other);
    std::vector<CContainerTrackAnimatedScaleEvent>::operator=(other);
    return *this;
}

void CContainerTracksAnimatedScale::Load(CMemoryStream *stream)
{
    stream->ReadString(*this);
    const int count = stream->ReadInt();
    typedef std::vector<CContainerTrackAnimatedScaleEvent> EventList;
    EventList::clear();
    for (int i = 0; i < count; ++i) {
        EventList::push_back(CContainerTrackAnimatedScaleEvent());
        EventList::back().Load(stream);
    }
}

void CContainerTrackAnimatedScriptEvent::Load(CMemoryStream *memoryStream)
{
    m_unk_0 = memoryStream->ReadInt();
    m_unk_4 = memoryStream->ReadInt();
    memoryStream->ReadString(m_unk_8);
}

void CContainerTrackAnimatedScript::Load(CMemoryStream* stream)
{
    int count = stream->ReadInt();
    m_unk_0.clear();

    for (int i = 0; i < count; ++i)
    {
        m_unk_0.push_back(CContainerTrackAnimatedScriptEvent());
        m_unk_0.back().Load(stream);
    }
}

DEFINED_IN_HEADER(CContainerTrackAnimatedSoundEvent::~CContainerTrackAnimatedSoundEvent() throw()
{
})

CContainerTrackAnimatedSoundEvent& CContainerTrackAnimatedSoundEvent::operator=(
    const CContainerTrackAnimatedSoundEvent& other)
{
    m_unk_0 = other.m_unk_0;
    m_unk_4 = other.m_unk_4;
    m_unk_8 = other.m_unk_8;
    m_unk_C = other.m_unk_C;
    m_unk_10 = other.m_unk_10;
    return *this;
}

void CContainerTrackAnimatedSoundEvent::Load(CMemoryStream* stream)
{
    stream->ReadString(m_unk_0);
    m_unk_4 = stream->ReadInt();
    m_unk_8 = stream->ReadInt();
    stream->ReadString(m_unk_C);
    m_unk_10 = stream->ReadChar() != 0;
}

CContainerTrackAnimatedSoundEvent::CContainerTrackAnimatedSoundEvent()
{
}

void CContainerTrackAnimatedSound::Load(CMemoryStream *stream)
{
    const int count = stream->ReadInt();
    m_unk_0.clear();
    for (int i = 0; i < count; ++i) {
        m_unk_0.push_back(CContainerTrackAnimatedSoundEvent());
        m_unk_0.back().Load(stream);
    }
}

CContainerTracksAnimatedObject::CContainerTracksAnimatedObject()
{
}

CContainerTracksAnimatedObject::CContainerTracksAnimatedObject(const CContainerTracksAnimatedObject &other)
    : m_unk_0(other.m_unk_0)
    , m_unk_4(other.m_unk_4)
    , m_unk_10(other.m_unk_10)
    , m_unk_1C(other.m_unk_1C)
    , m_unk_28(other.m_unk_28)
    , m_unk_34(other.m_unk_34)
    , m_unk_40(other.m_unk_40)
{
}

DEFINED_IN_HEADER(CContainerTracksAnimatedObject::~CContainerTracksAnimatedObject()
{
})

CContainerTracksAnimatedObject &CContainerTracksAnimatedObject::operator=(const CContainerTracksAnimatedObject &other)
{
    m_unk_0 = other.m_unk_0;
    m_unk_4 = other.m_unk_4;
    m_unk_10 = other.m_unk_10;
    m_unk_1C = other.m_unk_1C;
    m_unk_28 = other.m_unk_28;
    m_unk_34 = other.m_unk_34;
    m_unk_40 = other.m_unk_40;
    return *this;
}

void CContainerTracksAnimatedObject::Load(CMemoryStream *stream)
{
    m_unk_0 = stream->ReadInt();

    const int eventCount = stream->ReadInt();
    m_unk_4.clear();
    for (int i = 0; i < eventCount; ++i)
    {
        m_unk_4.push_back(CContainerTrackAnimatedEvent());
        m_unk_4.back().Load(stream);
    }

    const int positionCount = stream->ReadInt();
    m_unk_10.clear();
    for (int i = 0; i < positionCount; ++i)
    {
        m_unk_10.push_back(CContainerTracksAnimatedPos());
        m_unk_10.back().Load(stream);
    }

    const int rotationCount = stream->ReadInt();
    m_unk_1C.clear();
    for (int i = 0; i < rotationCount; ++i)
    {
        m_unk_1C.push_back(CContainerTracksAnimatedRot());
        m_unk_1C.back().Load(stream);
    }

    const int scaleCount = stream->ReadInt();
    m_unk_28.clear();
    for (int i = 0; i < scaleCount; ++i)
    {
        m_unk_28.push_back(CContainerTracksAnimatedScale());
        m_unk_28.back().Load(stream);
    }

    const int scriptCount = stream->ReadInt();
    m_unk_34.clear();
    for (int i = 0; i < scriptCount; ++i)
    {
        m_unk_34.push_back(CContainerTrackAnimatedScript());
        m_unk_34.back().Load(stream);
    }

    const int soundCount = stream->ReadInt();
    m_unk_40.clear();
    for (int i = 0; i < soundCount; ++i)
    {
        m_unk_40.push_back(CContainerTrackAnimatedSound());
        m_unk_40.back().Load(stream);
    }
}

DEFINED_IN_HEADER(CComponentCinematic::~CComponentCinematic() {})

void CComponentCinematic::Load(CMemoryStream *stream)
{
    m_unk_4 = stream->ReadInt();
    m_unk_8 = static_cast<char>(stream->ReadChar()) != '\0';
    m_unk_C = stream->ReadFloat();
    m_unk_10 = static_cast<char>(stream->ReadChar()) != '\0';
    m_unk_11 = static_cast<char>(stream->ReadChar()) != '\0';
    m_unk_12 = static_cast<char>(stream->ReadChar()) != '\0';

    int gameCount = stream->ReadInt();
    m_unk_14.clear();
    for (int i = 0; i < gameCount; ++i)
    {
        m_unk_14.push_back(CContainerTracksGame());
        m_unk_14.back().Load(stream);
    }

    int soundCount = stream->ReadInt();
    m_unk_20.clear();
    for (int i = 0; i < soundCount; ++i)
    {
        m_unk_20.push_back(CContainerTrackCinematicSound());
        m_unk_20.back().Load(stream);
    }

    int scriptCount = stream->ReadInt();
    m_unk_2C.clear();
    for (int i = 0; i < scriptCount; ++i)
    {
        m_unk_2C.push_back(CContainerTrackCinematicScript());
        m_unk_2C.back().Load(stream);
    }

    int cameraCount = stream->ReadInt();
    m_unk_38.clear();
    for (int i = 0; i < cameraCount; ++i)
    {
        m_unk_38.push_back(CContainerTrackCinematicCamera());
        m_unk_38.back().Load(stream);
    }

    int objectCount = stream->ReadInt();
    m_unk_44.clear();
    for (int i = 0; i < objectCount; ++i)
    {
        m_unk_44.push_back(CContainerTracksAnimatedObject());
        m_unk_44.back().Load(stream);
    }
}

void CContainerTracksGame::Load(CMemoryStream *stream)
{
    m_unk_0 = stream->ReadInt();
    const int count = stream->ReadInt();
    m_unk_4.clear();
    for (int i = 0; i < count; ++i) {
        m_unk_4.push_back(CContainerTrackCinematicGameEvent());
        m_unk_4.back().Load(stream);
    }
}

void CContainerTrackCinematicScript::Load(CMemoryStream *stream)
{
    const int count = stream->ReadInt();
    m_unk_0.clear();
    for (int i = 0; i < count; ++i) {
        m_unk_0.push_back(CContainerTrackCinematicScriptEvent());
        m_unk_0.back().Load(stream);
    }
}

void CContainerTrackRotEvent::Load(CMemoryStream *stream)
{
    stream->ReadString(m_unk_0);
    m_unk_4.X = stream->ReadFloat();
    m_unk_4.Y = stream->ReadFloat();
    m_unk_4.Z = stream->ReadFloat();
    m_unk_10 = stream->ReadInt();
    m_unk_14 = stream->ReadInt();
}

void CContainerTrackAnimatedEvent::Load(CMemoryStream *stream)
{
    stream->ReadString(m_unk_0);
    m_unk_4 = stream->ReadInt();
    m_unk_8 = stream->ReadFloat();
    m_unk_C = stream->ReadInt();
    m_unk_10 = stream->ReadInt();
}

CContainerTrackAnimatedSoundEvent::CContainerTrackAnimatedSoundEvent(const CContainerTrackAnimatedSoundEvent &other)
    : m_unk_0(other.m_unk_0), m_unk_4(other.m_unk_4), m_unk_8(other.m_unk_8), m_unk_C(other.m_unk_C), m_unk_10(other.m_unk_10)
{
}

CComponentCinematic::CComponentCinematic()
{
}

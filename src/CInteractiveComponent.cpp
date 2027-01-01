#include "game/CInteractiveComponent.h"
#include "game/Application.h"
#include "game/C9mmSceneManager.h"
#include "game/CComponentInteractive.h"
#include "game/CDoorComponent.h"
#include "game/CGameObject.h"
#include "game/CGlobalRootSceneNode.h"
#include "game/CLevel.h"
#include "game/CLuaScriptManager.h"
#include "game/CMemoryStream.h"
#include "game/CZone.h"
#include "game/PlayerComponent.h"
#include "glitch/core/CMatrix4.h"
#include "glitch/core/quaternion.h"
#include "glitch/core/vector2d.h"
#include "glitch/scene/ISceneNode.h"
#include "glitch/scene/ISceneNodeAnimator.h"
#include "glitch/scene/ITimelineController.h"
#include <math.h>
#include <stdio.h>
#include <string.h>

extern C9mmSceneManager *g_sceneManager;
glitch::scene::ISceneNode *ConstructColladaScene(const char *);

enum EInteractionType { INTERACTION_ICON = 3 };
enum EIconState { ICON_FAR, ICON_CLOSE, ICON_PRESSED };
static const int DOOR_OBJECT = 20001;
static const int DOOR_COMPONENT = 0x2B;
static const int EVENT_SET_PROPERTY = 0xE;

struct SetPropertyEvent {
    const char *m_name;
    const bool *m_value;
};

DEFINED_IN_HEADER(CComponentInteractive::~CComponentInteractive() {})

static inline bool IsZoneActive(const CZone *zone)
{
    return zone && zone->m_unk_8C > 0;
}

CInteractiveComponent::CInteractiveComponent(CGameObject *gameObject)
    : IComponent(gameObject), m_componentInteractive(NULL), m_sceneNode(NULL), m_unk_5C(0)
{
    CInteractiveComponent::ResetComponent();
}

void CInteractiveComponent::ResetComponent()
{
    m_unk_D = 1;
    m_state = 0;
}

int CInteractiveComponent::GetType() const
{
    return 0x2a;
}

void CInteractiveComponent::ReInit()
{
}

void CInteractiveComponent::SetState(CInteractiveComponent::EInteractiveIconState value)
{
    m_state = value;
}

void CInteractiveComponent::UpdateIconAnimation()
{
    if (!m_sceneNodeAnimator)
        return;
    glitch::scene::ITimelineController *timeline = m_sceneNodeAnimator->getTimelineCtrl();
    if (!timeline)
        return;
    if (!timeline->getClipCount())
        return;

    bool isAvailable = true;
    if (m_gameObject->m_unk_7C == DOOR_OBJECT)
        isAvailable = !static_cast<CDoorComponent *>(m_gameObject->GetComponent(DOOR_COMPONENT))->IsLocked();

    const char *clipName = NULL;
    switch (m_state) {
    case ICON_FAR:
        clipName = isAvailable ? "icon_active_far" : "icon_inactive_far";
        break;
    case ICON_CLOSE:
        clipName = isAvailable ? "icon_active_close" : "icon_inactive_close";
        break;
    case ICON_PRESSED:
        clipName = isAvailable ? "icon_active_pressed" : "icon_inactive_pressed";
        break;
    }

    const int clip = timeline->getClipIndex(clipName);
    if (clip >= 0 && clip != timeline->getCurrentClipIndex())
        timeline->setClip(clip);
}

static inline bool IsEvent(int event, int expected)
{
    return event == expected;
}

void CInteractiveComponent::OnEvent(int event, const void *data)
{
    if (IsEvent(event, EVENT_SET_PROPERTY)) {
        const SetPropertyEvent *property = static_cast<const SetPropertyEvent *>(data);
        if (strcmp(property->m_name, "Interactive") == 0)
            Enable(*property->m_value);
    }
}

void CInteractiveComponent::Init()
{
    m_gameObject->m_componentListenerArray.AddComponent(this);
}

CInteractiveComponent::~CInteractiveComponent()
{
    if (m_componentInteractive && m_componentInteractive != m_unk_8)
        delete m_componentInteractive;
    if (m_sceneNode) {
        m_sceneNode->remove();
        m_sceneNode->drop();
    }
}

void CInteractiveComponent::SaveSave(CMemoryStream *memoryStream)
{
    memoryStream->WriteBool(m_unk_D);
    memoryStream->WriteInt(m_state);
}

Capsule CInteractiveComponent::GetInteractCapsule()
{
    Capsule capsule;
    capsule.m_unk_0 = glitch::core::vector3df(0.0f, 0.0f, 0.0f);
    capsule.m_unk_C = capsule.m_unk_0 + glitch::core::vector3df(0.0f, 0.0f, m_unk_30);
    capsule.m_unk_18 = m_unk_34;
    return capsule;
}

void CInteractiveComponent::ShowInteractInterface(bool isShown)
{
    if (m_unk_4C == INTERACTION_ICON && m_sceneNode) {
        if (isShown)
            m_state = ICON_CLOSE;
        else
            m_state = ICON_FAR;
    } else {
        CLevel::GetLevel()->ShowInteractButton(isShown, m_unk_4C);
    }
}

void CInteractiveComponent::SaveLoad(CMemoryStream *stream)
{
    try {
        m_unk_D = stream->ReadBool();
        m_state = stream->ReadInt();
        Enable(m_unk_D);
    } catch (...) {
    }
}

bool CInteractiveComponent::CheckAngle(CGameObject *object)
{
    if (m_unk_3C > 0.0f) {
        const glitch::core::vector3df offset = m_gameObject->m_unk_58 - object->m_unk_58;
        const float viewX = object->m_unk_A8.X;
        const float viewY = object->m_unk_A8.Y;
        float directionX = offset.X;
        float directionY = offset.Y;
        if (m_gameObject->m_unk_7C == DOOR_OBJECT) {
            // doors have two sides
            if (offset.dotProduct(m_gameObject->m_unk_A8) > 0.0f) {
                directionX = m_gameObject->m_unk_A8.X;
                directionY = m_gameObject->m_unk_A8.Y;
            } else {
                directionX = -m_gameObject->m_unk_A8.X;
                directionY = -m_gameObject->m_unk_A8.Y;
            }
        }

        const float viewAngle = glitch::core::vector2df(viewX, viewY).getAngle();
        float difference = static_cast<float>(glitch::core::vector2df(directionX, directionY).getAngle()) - viewAngle;
        while (difference >= 180.0f)
            difference -= 360.0f;
        while (difference < -180.0f)
            difference += 360.0f;
        return __builtin_fabsf(difference) <= m_unk_3C;
    }
    return true;
}

void CInteractiveComponent::Update(int)
{
    if (m_unk_4C != INTERACTION_ICON || !m_sceneNode)
        return;

    if (!CLevel::GetLevel()->GetPlayerComponent()->IsWatchingCinematic()
        && (CLevel::GetLevel()->GetPlayer()->m_unk_58 - m_gameObject->m_unk_58).getLength() < m_componentInteractive->m_unk_10
        && m_unk_D && IsZoneActive(m_gameObject->m_unk_CC)) {
        m_sceneNode->setVisible(true);
        UpdateIconAnimation();
    } else {
        m_sceneNode->setVisible(false);
    }
}

void CInteractiveComponent::Enable(bool isEnabled)
{
    m_unk_D = isEnabled && !CLevel::GetLevel()->GetPlayerComponent()->IsWatchingCinematic();
    if (m_unk_4C == INTERACTION_ICON && m_sceneNode) {
        const bool isVisible = m_unk_D && IsZoneActive(m_gameObject->m_unk_CC)
            && !CLevel::GetLevel()->GetPlayerComponent()->IsWatchingCinematic()
            && (CLevel::GetLevel()->GetPlayer()->m_unk_58 - m_gameObject->m_unk_58).getLength() < m_componentInteractive->m_unk_10;
        m_sceneNode->setVisible(isVisible);
    }
}

void CInteractiveComponent::Unavailable()
{
    int scriptFunction = m_unk_48;
    if (scriptFunction == -1)
        return;

    if (!CLuaScriptManager::Singleton)
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 0xa3,
               "../../src/Gameplay/Core/Scripts/LuaScript.h");

    CLuaScriptManager::Singleton->StartFunction(scriptFunction, 0, NULL);
}

void CInteractiveComponent::Deactivate()
{
    int scriptFunction = m_unk_44;
    if (scriptFunction == -1)
        return;

    if (!CLuaScriptManager::Singleton)
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 0xa3,
               "../../src/Gameplay/Core/Scripts/LuaScript.h");

    CLuaScriptManager::Singleton->StartFunction(scriptFunction, 0, NULL);
}

void CInteractiveComponent::Activate()
{
    int scriptFunction = m_unk_40;
    if (scriptFunction == -1)
        return;

    if (!CLuaScriptManager::Singleton)
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 0xa3,
               "../../src/Gameplay/Core/Scripts/LuaScript.h");

    CLuaScriptManager::Singleton->StartFunction(scriptFunction, 0, NULL);
}

void CInteractiveComponent::Interact(CGameObject *object)
{
    int lastInteraction = m_unk_5C;
    int deadline = static_cast<int>(static_cast<unsigned int>(lastInteraction) + 200);
    if (lastInteraction && deadline >= Application::GetInstance()->m_unk_70)
        return;

    printf("last = %d || GameTime %d\n", m_unk_5C, Application::GetInstance()->m_unk_70);
    m_unk_5C = Application::GetInstance()->m_unk_70;
    m_state = EINTERACTIVE_ICON_STATE_2;

    if (m_gameObject->m_unk_7C == DOOR_OBJECT)
    {
        CDoorComponent *door = static_cast<CDoorComponent *>(m_gameObject->GetComponent(DOOR_COMPONENT));
        door->Interact(object);
        return;
    }

    Activate();
}

void CInteractiveComponent::CheckKeyboardInteract(CGameObject *object)
{
    if (m_unk_4C == 3)
        Interact(object);
}

void CInteractiveComponent::Load(CMemoryStream *stream)
{
    if (stream) {
        m_componentInteractive = new CComponentInteractive();
        m_componentInteractive->Load(stream);
    } else {
        m_componentInteractive = static_cast<CComponentInteractive *>(m_unk_8);
    }
    if (!m_componentInteractive)
        printf("assert %s failed(%d) %s\n", "m_pLocalTemplate", 102,
               "/Developer/Gameloft/9mm/trunk/prj/MacOsx/../../src/Gameplay/Core/Components/InteractiveComponent.cpp");

    m_unk_30 = m_componentInteractive->m_unk_8;
    m_unk_34 = m_componentInteractive->m_unk_C;
    m_unk_38 = m_componentInteractive->m_unk_10;
    m_unk_3C = m_componentInteractive->m_unk_14;
    m_unk_4C = m_componentInteractive->m_unk_1C;
    if (m_unk_4C == INTERACTION_ICON && m_componentInteractive->m_unk_20.length() != 0) {
        m_sceneNode = ConstructColladaScene(m_componentInteractive->m_unk_20.c_str());
        if (m_sceneNode) {
            m_sceneNodeAnimator = m_sceneNode->getAnimators().front();

            glitch::core::matrix4 rotation;
            rotation.setRotationDegrees(m_gameObject->m_unk_64);
            m_sceneNode->setRotation(rotation);
            m_sceneNode->setPosition(m_gameObject->m_unk_58);
            g_sceneManager->m_globalRootSceneNode->addChild(m_sceneNode);
        } else {
            m_unk_4C = 0;
        }
    }
    m_unk_D = m_componentInteractive->m_unk_4;

    const char *script = m_componentInteractive->m_unk_18.c_str();
    const int scriptLength = m_componentInteractive->m_unk_18.length();
    CLuaScriptManager::GetInstance()->LoadFromBuffer(script, scriptLength, "interactive", true);

    char name[128];
    sprintf(name, "Obj%d_OnEnter", m_gameObject->m_unk_54);
    m_unk_40 = CLuaScriptManager::GetInstance()->GetFuncRef(name);
    sprintf(name, "Obj%d_OnExit", m_gameObject->m_unk_54);
    m_unk_44 = CLuaScriptManager::GetInstance()->GetFuncRef(name);
    sprintf(name, "Obj%d_WhileOut", m_gameObject->m_unk_54);
    m_unk_48 = CLuaScriptManager::GetInstance()->GetFuncRef(name);
}

CComponentInteractive::CComponentInteractive()
{
}

void CComponentInteractive::Load(CMemoryStream *memoryStream)
{
    m_unk_4 = memoryStream->ReadChar() != '\0';
    m_unk_8 = memoryStream->ReadFloat();
    m_unk_C = memoryStream->ReadFloat();
    m_unk_10 = memoryStream->ReadFloat();
    m_unk_14 = memoryStream->ReadFloat();
    memoryStream->ReadString(m_unk_18);
    m_unk_1C = memoryStream->ReadInt();
    memoryStream->ReadString(m_unk_20);
}

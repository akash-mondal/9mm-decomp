#include "game/CComponentInteractive.h"
#include "functions.h"
#include "globals.h"
#include "game/CMemoryStream.h"
#include "game/CInteractiveComponent.h"
#include "game/CLuaScriptManager.h"
#include "game/CGameObject.h"
#include "game/C9mmSceneManager.h"
#include "game/CGlobalRootSceneNode.h"
#include "glitch/core/CMatrix4.h"
#include "glitch/core/quaternion.h"
#include "glitch/scene/ISceneNode.h"
#include "game/Application.h"
#include "game/CDoorComponent.h"
#include "game/CLevel.h"
#include "game/CZone.h"
#include "game/PlayerComponent.h"
#include "glitch/core/vector2d.h"
#include "game/CComponentListenerArray.h"

extern C9mmSceneManager *g_sceneManager;
glitch::scene::ISceneNode *ConstructColladaScene(const char *);

DEFINED_IN_HEADER(CComponentInteractive::~CComponentInteractive() {})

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

void CInteractiveComponent::Load(CMemoryStream *stream)
{
    if (stream != 0) {
        m_componentInteractive = new CComponentInteractive();
        m_componentInteractive->Load(stream);
    } else {
        m_componentInteractive = static_cast<CComponentInteractive *>(m_unk_8);
    }

    if (m_componentInteractive == 0) {
        printf("assert %s failed(%d) %s\n", "m_pLocalTemplate", 102,
               "/Developer/Gameloft/9mm/trunk/prj/MacOsx/../../src/Gameplay/Core/Components/InteractiveComponent.cpp");
    }

    m_unk_30 = m_componentInteractive->m_unk_8;
    m_unk_34 = m_componentInteractive->m_unk_C;
    m_unk_38 = m_componentInteractive->m_unk_10;
    m_unk_3C = m_componentInteractive->m_unk_14;
    m_unk_4C = m_componentInteractive->m_unk_1C;
    if (m_unk_4C == 3 && !m_componentInteractive->m_unk_20.empty()) {
        m_sceneNode = ConstructColladaScene(m_componentInteractive->m_unk_20.c_str());
        if (m_sceneNode == 0) {
            m_unk_4C = 0;
        } else {
            m_sceneNodeAnimator = m_sceneNode->getAnimators().front();

            glitch::core::matrix4 matrix(glitch::core::matrix4::E_CONSTRUCTOR_2);
            const float degToRad = 0.017453292f;
            glitch::core::vector3df rotation;
            rotation.X = m_gameObject->m_unk_64.X * degToRad;
            rotation.Y = m_gameObject->m_unk_64.Y * degToRad;
            rotation.Z = m_gameObject->m_unk_64.Z * degToRad;
            matrix.setRotationRadians(rotation);

            glitch::core::quaternion quaternion;
            quaternion = matrix;
            m_sceneNode->setRotation(quaternion);
            m_sceneNode->setPosition(m_gameObject->m_unk_58);
            g_sceneManager->m_globalRootSceneNode->addChild(m_sceneNode);
        }
    }

    m_unk_D = m_componentInteractive->m_unk_4;

    if (CLuaScriptManager::Singleton == 0) {
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 163,
               "../../src/Gameplay/Core/Scripts/LuaScript.h");
    }
    CLuaScriptManager::Singleton->LoadFromBuffer(
        m_componentInteractive->m_unk_18.c_str(),
        static_cast<int>(m_componentInteractive->m_unk_18.length()),
        "interactive", true);

    char name[128];
    sprintf(name, "Obj%d_OnEnter", m_gameObject->m_unk_54);
    if (CLuaScriptManager::Singleton == 0) {
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 163,
               "../../src/Gameplay/Core/Scripts/LuaScript.h");
    }
    m_unk_40 = CLuaScriptManager::Singleton->GetFuncRef(name);

    sprintf(name, "Obj%d_OnExit", m_gameObject->m_unk_54);
    if (CLuaScriptManager::Singleton == 0) {
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 163,
               "../../src/Gameplay/Core/Scripts/LuaScript.h");
    }
    m_unk_44 = CLuaScriptManager::Singleton->GetFuncRef(name);

    sprintf(name, "Obj%d_WhileOut", m_gameObject->m_unk_54);
    if (CLuaScriptManager::Singleton == 0) {
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 163,
               "../../src/Gameplay/Core/Scripts/LuaScript.h");
    }
    m_unk_48 = CLuaScriptManager::Singleton->GetFuncRef(name);
}

void CInteractiveComponent::CheckKeyboardInteract(CGameObject *object)
{
    if (m_unk_4C == 3)
        Interact(object);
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

    if (m_gameObject->m_unk_7C == 0x4e21)
    {
        CDoorComponent *door = static_cast<CDoorComponent *>(m_gameObject->GetComponent(0x2b));
        door->Interact(object);
        return;
    }

    Activate();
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

void CInteractiveComponent::Enable(bool enabled)
{
    bool active = false;
    if (enabled)
        active = !CLevel::GetLevel()->GetPlayerComponent()->IsWatchingCinematic();

    m_unk_D = active;

    if (m_unk_4C != 3 || !m_sceneNode)
        return;

    bool visible = false;
    if (active &&
        m_gameObject->m_unk_CC &&
        m_gameObject->m_unk_CC->m_unk_8C > 0 &&
        !CLevel::GetLevel()->GetPlayerComponent()->IsWatchingCinematic())
    {
        CGameObject *player = CLevel::GetLevel()->GetPlayer();
        float offsetX = player->m_unk_58.X - m_gameObject->m_unk_58.X;
        float offsetY = player->m_unk_58.Y - m_gameObject->m_unk_58.Y;
        float offsetZ = player->m_unk_58.Z - m_gameObject->m_unk_58.Z;
        float distance = __builtin_sqrtf(offsetX * offsetX + offsetY * offsetY + offsetZ * offsetZ);
        visible = distance < m_componentInteractive->m_unk_10;
    }

    m_sceneNode->setVisible(visible);
}

void CInteractiveComponent::Update(int)
{
    if (m_unk_4C != 3 || !m_sceneNode)
        return;

    if (!CLevel::GetLevel()->GetPlayerComponent()->IsWatchingCinematic())
    {
        CGameObject *owner = m_gameObject;
        CGameObject *player = CLevel::GetLevel()->GetPlayer();
        float offsetX = player->m_unk_58.X - owner->m_unk_58.X;
        float offsetY = player->m_unk_58.Y - owner->m_unk_58.Y;
        float offsetZ = player->m_unk_58.Z - owner->m_unk_58.Z;
        float distance = __builtin_sqrtf(offsetX * offsetX + offsetY * offsetY + offsetZ * offsetZ);

        if (distance < m_componentInteractive->m_unk_10 &&
            m_unk_D &&
            owner->m_unk_CC &&
            owner->m_unk_CC->m_unk_8C > 0)
        {
            m_sceneNode->setVisible(true);
            UpdateIconAnimation();
            return;
        }
    }

    m_sceneNode->setVisible(false);
}

bool CInteractiveComponent::CheckAngle(CGameObject *object)
{
    if (!(m_unk_3C > 0.0f))
        return true;

    const glitch::core::vector2df targetDirection(object->m_unk_A8.X, object->m_unk_A8.Y);
    CGameObject *owner = m_gameObject;
    float directionX = owner->m_unk_58.X - object->m_unk_58.X;
    float directionY = owner->m_unk_58.Y - object->m_unk_58.Y;

    if (owner->m_unk_7C == 0x4e21)
    {
        float directionZ = owner->m_unk_58.Z - object->m_unk_58.Z;
        float dot = directionX * owner->m_unk_A8.X +
                    directionY * owner->m_unk_A8.Y +
                    directionZ * owner->m_unk_A8.Z;

        if (dot > 0.0f)
        {
            directionX = owner->m_unk_A8.X;
            directionY = owner->m_unk_A8.Y;
        }
        else
        {
            directionX = -owner->m_unk_A8.X;
            directionY = -owner->m_unk_A8.Y;
        }
    }

    const glitch::core::vector2df objectDirection(directionX, directionY);
    float angle = static_cast<float>(targetDirection.getAngle());
    float angleOffset = static_cast<float>(objectDirection.getAngle()) - angle;

    while (angleOffset >= 180.0f)
        angleOffset -= 360.0f;

    while (angleOffset < -180.0f)
        angleOffset += 360.0f;

    return __builtin_fabsf(angleOffset) <= m_unk_3C;
}

void CInteractiveComponent::SaveLoad(CMemoryStream *stream)
{
    m_unk_D = stream->ReadBool();
    m_state = stream->ReadInt();
    Enable(m_unk_D);
}

void CInteractiveComponent::SaveSave(CMemoryStream *memoryStream)
{
    memoryStream->WriteBool(m_unk_D);
    memoryStream->WriteInt(m_state);
}

void CInteractiveComponent::Init()
{
    reinterpret_cast<CComponentListenerArray *>(reinterpret_cast<int>(m_gameObject) + 0x140)->AddComponent(this);
}

void CInteractiveComponent::SetState(CInteractiveComponent::EInteractiveIconState value)
{
    m_state = value;
}

void CInteractiveComponent::ReInit()
{
}

int CInteractiveComponent::GetType() const
{
    return 0x2a;
}

void CInteractiveComponent::ResetComponent()
{
    m_unk_D = 1;
    m_state = 0;
}

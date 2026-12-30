// CInteractiveComponent_e2.cpp
#include "game/CInteractiveComponent.h"
#include "game/Application.h"
#include "game/CDoorComponent.h"
#include "game/CGameObject.h"
#include "game/CLevel.h"
#include "game/CLuaScriptManager.h"
#include "game/CMemoryStream.h"
#include "game/CComponentInteractive.h"
#include "game/CZone.h"
#include "game/PlayerComponent.h"
#include "glitch/core/vector2d.h"
#include "glitch/scene/ISceneNode.h"

void CInteractiveComponent::SaveLoad(CMemoryStream *stream)
{
    m_unk_D = stream->ReadBool();
    m_state = stream->ReadInt();
    Enable(m_unk_D);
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
    if (lastInteraction != 0)
    {
        int gameTime = Application::GetInstance()->m_unk_70;
        long long interactionDeadline = static_cast<long long>(lastInteraction) + 200;
        if (interactionDeadline > 0x7fffffffLL)
            interactionDeadline -= 0x100000000LL;
        else if (interactionDeadline < -0x80000000LL)
            interactionDeadline += 0x100000000LL;
        if (static_cast<unsigned int>(interactionDeadline) >=
            static_cast<unsigned int>(gameTime))
            return;
    }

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

void CInteractiveComponent::CheckKeyboardInteract(CGameObject *object)
{
    if (m_unk_4C == 3)
        Interact(object);
}

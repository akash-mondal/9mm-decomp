#include "game/CDoorComponent.h"
#include "game/CGameObject.h"
#include "game/CComponentDoor.h"
#include "game/CAnimationComponent.h"
#include "game/CInteractiveComponent.h"
#include "game/CCollisionComponent.h"
#include "game/CLevel.h"
#include "game/PlayerComponent.h"
#include "game/CZonesManager.h"
#include "game/CZonePortal.h"
#include "game/CLuaScriptManager.h"
#include "game/VoxSoundManager.h"
#include "glitch/scene/ISceneNode.h"

void CDoorComponent::SetOpened(bool opened, bool front, bool instant, bool playSound)
{
    m_isOpened = opened;
    if (opened) {
        m_unk_30 = front;
        if (m_unk_34)
            m_unk_34->m_unk_50 = front;
        if (m_unk_38)
            m_unk_38->m_unk_50 = !m_unk_30;

        const char *animName = front ? m_unk_1C.c_str() : m_unk_24.c_str();
        m_gameObject->m_animationComponent->PlayAnimation(animName, 0);
        if (m_gameObject->m_animationComponent->m_unk_14)
            m_gameObject->m_animationComponent->m_unk_34 = false;

        if (instant) {
            CAnimationComponent *animation = m_gameObject->m_animationComponent;
            animation->m_unk_3C = animation->m_unk_2C;
        } else {
            m_gameObject->m_interactiveComponent->Activate();
            glitch::scene::ISceneNode *sceneNode = m_gameObject->GetSceneNode();
            const glitch::core::aabbox3df &bounds = sceneNode->getTransformedBoundingBox();
            glitch::core::aabbox3df area;
            area.MinEdge.X = bounds.MinEdge.X - 10.0f;
            area.MinEdge.Y = bounds.MinEdge.Y - 10.0f;
            area.MinEdge.Z = bounds.MinEdge.Z - 10.0f;
            area.MaxEdge.X = bounds.MaxEdge.X + 10.0f;
            area.MaxEdge.Y = bounds.MaxEdge.Y + 10.0f;
            area.MaxEdge.Z = bounds.MaxEdge.Z + 10.0f;
            CLevel::GetLevel()->FreeEffectsInArea(area);
        }

        if (!playSound)
            return;

        const char *soundName = m_componentDoor->m_unk_1C.c_str();
        if (VoxSoundManager::Singleton == 0)
            printf("assert %s failed(%d) %s\n", "0 != Singleton", 61, "../../src/IO/Audio/VoxSoundManager.h");
        if (!VoxSoundManager::Singleton->SoundIs3D(soundName)) {
            glitch::core::vector3df soundPos(0.0f, 0.0f, 0.0f);
            const char *playName = m_componentDoor->m_unk_1C.c_str();
            if (VoxSoundManager::Singleton == 0)
                printf("assert %s failed(%d) %s\n", "0 != Singleton", 61, "../../src/IO/Audio/VoxSoundManager.h");
            VoxSoundManager::Singleton->Play(playName, soundPos, 0, false);
        } else {
            CGameObject *object = m_gameObject;
            const char *playName = m_componentDoor->m_unk_1C.c_str();
            if (VoxSoundManager::Singleton == 0)
                printf("assert %s failed(%d) %s\n", "0 != Singleton", 61, "../../src/IO/Audio/VoxSoundManager.h");
            VoxSoundManager::Singleton->Play(playName, object->m_unk_58, 0, false);
        }
    } else {
        if (m_unk_34)
            m_unk_34->m_unk_50 = false;
        if (m_unk_38)
            m_unk_38->m_unk_50 = false;

        const char *animName = m_unk_30 ? m_unk_20.c_str() : m_unk_28.c_str();
        m_gameObject->m_animationComponent->PlayAnimation(animName, 0);
        if (m_gameObject->m_animationComponent->m_unk_14)
            m_gameObject->m_animationComponent->m_unk_34 = false;

        if (instant) {
            CAnimationComponent *animation = m_gameObject->m_animationComponent;
            animation->m_unk_3C = animation->m_unk_2C;
        } else {
            m_gameObject->m_interactiveComponent->Deactivate();
        }

        if (!playSound)
            return;

        const char *soundName = m_componentDoor->m_unk_20.c_str();
        if (VoxSoundManager::Singleton == 0)
            printf("assert %s failed(%d) %s\n", "0 != Singleton", 61, "../../src/IO/Audio/VoxSoundManager.h");
        if (!VoxSoundManager::Singleton->SoundIs3D(soundName)) {
            glitch::core::vector3df soundPos(0.0f, 0.0f, 0.0f);
            const char *playName = m_componentDoor->m_unk_20.c_str();
            if (VoxSoundManager::Singleton == 0)
                printf("assert %s failed(%d) %s\n", "0 != Singleton", 61, "../../src/IO/Audio/VoxSoundManager.h");
            VoxSoundManager::Singleton->Play(playName, soundPos, 0, false);
        } else {
            CGameObject *object = m_gameObject;
            const char *playName = m_componentDoor->m_unk_20.c_str();
            if (VoxSoundManager::Singleton == 0)
                printf("assert %s failed(%d) %s\n", "0 != Singleton", 61, "../../src/IO/Audio/VoxSoundManager.h");
            VoxSoundManager::Singleton->Play(playName, object->m_unk_58, 0, false);
        }
    }
}

int CDoorComponent::Interact(CGameObject *interactor)
{
    if (m_isLocked) {
        m_gameObject->m_interactiveComponent->Unavailable();
        m_gameObject->m_interactiveComponent->SetState(CInteractiveComponent::EINTERACTIVE_ICON_STATE_2);
    } else if (m_isOpened) {
        SetOpened(false, false, false, true);
    } else {
        bool playerInFront = false;
        if (interactor) {
            CGameObject *doorObject = m_gameObject;
            float dot = (interactor->m_unk_58.X - doorObject->m_unk_58.X) * doorObject->m_unk_A8.X
                      + (interactor->m_unk_58.Y - doorObject->m_unk_58.Y) * doorObject->m_unk_A8.Y
                      + (interactor->m_unk_58.Z - doorObject->m_unk_58.Z) * doorObject->m_unk_A8.Z;
            playerInFront = dot < 0.0f;
        }

        PlayerComponent *playerComponent = CLevel::GetLevel()->GetPlayerComponent();
        char script[512];
        if (playerComponent->m_unk_3B0) {
            sprintf(script,
                "function kickDoor ()\n"
                "PlayMCBlockingAnimation(\"%s\")\n"
                "Wait(%d)\n"
                "DoorOpen(%d, %s, %s)\n"
                "end\n"
                "StartInNewThread(kickDoor)\n",
                "mc_open_door", 700, m_gameObject->m_unk_54, "true",
                playerInFront ? "true" : "false");
        } else {
            sprintf(script,
                "function kickDoor ()\n"
                "PlayMCBlockingAnimation(\"%s\")\n"
                "Wait(%d)\n"
                "PlaySoundAtPosition(\"%s, %f, %f, %f\")\n"
                "DoorOpen(%d, %s, %s)\n"
                "end\n"
                "StartInNewThread(kickDoor)\n",
                "mc_open_door_kick", 700, "sfx_smash_wood_door",
                m_gameObject->m_unk_58.X, m_gameObject->m_unk_58.Y, m_gameObject->m_unk_58.Z,
                m_gameObject->m_unk_54, "true",
                playerInFront ? "true" : "false");
        }

        if (CLuaScriptManager::Singleton == 0)
            printf("assert %s failed(%d) %s\n", "0 != Singleton", 163, "../../src/Gameplay/Core/Scripts/LuaScript.h");
        CLuaScriptManager::Singleton->LoadFromString(script);
    }
    return 0;
}

void CDoorComponent::Update(int)
{
    if (m_isAutoClosed && m_isOpened) {
        CGameObject *player = CLevel::GetLevel()->GetPlayer();
        float offsetX = m_gameObject->m_unk_58.X - player->m_unk_58.X;
        float offsetY = m_gameObject->m_unk_58.Y - player->m_unk_58.Y;
        float offsetZ = m_gameObject->m_unk_58.Z - player->m_unk_58.Z;
        if (offsetX * offsetX + offsetY * offsetY + offsetZ * offsetZ >= 90000.0f) {
            float dot = offsetX * player->m_unk_A8.X + offsetY * player->m_unk_A8.Y + offsetZ * player->m_unk_A8.Z;
            if (dot < 0.0f)
                SetOpened(false, false, false, true);
        }
    }

    m_gameObject->m_interactiveComponent->Enable(m_isEnabled && !m_isOpened);

    bool portalOpen;
    if (m_isOpened) {
        portalOpen = true;
    } else {
        CAnimationComponent *animation = m_gameObject->m_animationComponent;
        portalOpen = false;
        if (animation->m_unk_14 != 0) {
            if (animation->m_unk_40 != 0)
                portalOpen = animation->m_unk_34 != 0;
            else
                portalOpen = true;
        }
    }

    int portalId = m_unk_18;
    if (portalId > 0) {
        if (CZonesManager::Singleton == 0)
            printf("assert %s failed(%d) %s\n", "0 != Singleton", 86, "../../src/Gameplay/Core/Zones/ZonesManager.h");
        CZonePortal *portal = CZonesManager::Singleton->FindPortal(portalId);
        portal->m_unk_C = portalOpen;
    }
}

void CDoorComponent::Init()
{
    m_unk_30 = false;
    SetOpened(m_componentDoor->m_unk_18, false, true, false);

    m_isLocked = m_componentDoor->m_unk_19;
    m_isEnabled = m_componentDoor->m_unk_1A;
    m_gameObject->m_interactiveComponent->Enable(m_isEnabled);
    m_isAutoClosed = m_componentDoor->m_unk_1B;
    m_gameObject->m_componentListenerArray.AddComponent(this);

    int firstObjectId = m_componentDoor->m_unk_24;
    CGameObject *firstObject = CLevel::GetLevel()->FindObject(firstObjectId);
    if (firstObject) {
        CCollisionComponent *collision = static_cast<CCollisionComponent *>(firstObject->GetComponent(0xe));
        firstObject->SetPosition(m_gameObject->m_unk_58);
        firstObject->SetScale(m_gameObject->m_scale);
        firstObject->SetRotation(m_gameObject->m_unk_64);
        m_unk_34 = collision;
        if (collision)
            collision->m_unk_50 = false;
    } else {
        m_unk_34 = 0;
    }

    int secondObjectId = m_componentDoor->m_unk_28;
    CGameObject *secondObject = CLevel::GetLevel()->FindObject(secondObjectId);
    if (secondObject) {
        CCollisionComponent *collision = static_cast<CCollisionComponent *>(secondObject->GetComponent(0xe));
        secondObject->SetPosition(m_gameObject->m_unk_58);
        secondObject->SetScale(m_gameObject->m_scale);
        secondObject->SetRotation(m_gameObject->m_unk_64);
        m_unk_38 = collision;
        if (collision)
            collision->m_unk_50 = false;
    } else {
        m_unk_38 = 0;
    }
}

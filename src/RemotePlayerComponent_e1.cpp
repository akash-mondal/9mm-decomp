#include "game/RemotePlayerComponent.h"
#include "game/CComponentRemotePlayerComponent.h"
#include "game/CComponentWeapon.h"
#include "game/CGameObject.h"
#include "game/CLevel.h"
#include "game/CSpawnPointObject.h"
#include "game/CWeaponComponent.h"
#include "game/CZonesManager.h"
#include "game/PlayerAnimationComponent.h"
#include "glitch/scene/ISceneNode.h"
#include <stdio.h>

int RemotePlayerComponent::GetType() const
{
    return 0x22;
}

void RemotePlayerComponent::ResetComponent()
{
    ReInit();
}

void RemotePlayerComponent::Enable(bool)
{
}

__attribute__((optnone))
void RemotePlayerComponent::onEvent(const IEvent *, const EventManager *)
{
}

CWeaponComponent *RemotePlayerComponent::GetWeaponComponent()
{
    return m_weaponComponent;
}

float RemotePlayerComponent::GetHeight() const
{
    if (m_unk_71)
        return 110.0f;
    return 180.0f;
}

void RemotePlayerComponent::AttachWeaponNode()
{
    if (!m_weaponComponent)
        return;

    if (m_unk_24) {
        m_unk_24->addChild(m_weaponComponent->m_unk_34);
        if (!m_weaponComponent)
            return;
    }

    if (!m_unk_28)
        return;
    if (!m_weaponComponent->m_componentWeapon->m_unk_C)
        return;

    m_unk_28->addChild(m_weaponComponent->m_unk_38);
}

bool RemotePlayerComponent::IsInvulnerable()
{
    return m_unk_34 > 0;
}

int RemotePlayerComponent::GetCurrentWeaponId()
{
    if (m_weaponComponent)
        return m_weaponComponent->GetWeaponID();
    return 0;
}

void RemotePlayerComponent::Load(CMemoryStream *stream)
{
    if (stream) {
        m_componentRemotePlayerComponent = new CComponentRemotePlayerComponent();
        m_componentRemotePlayerComponent->Load(stream);
    } else {
        m_componentRemotePlayerComponent =
            static_cast<CComponentRemotePlayerComponent *>(IComponent::m_unk_8);
    }

    if (!m_componentRemotePlayerComponent) {
        printf("assert %s failed(%d) %s\n", "m_pLocalTemplate", 0x8a,
               "/Developer/Gameloft/9mm/trunk/prj/MacOsx/../../src/Gameplay/Core/Components/Player/RemotePlayerComponent.cpp");
    }
}

void RemotePlayerComponent::Shoot()
{
    if (IComponent::m_gameObject->IsDead())
        return;

    m_weaponComponent->m_gameObject = IComponent::m_gameObject;
    m_weaponComponent->m_unk_79 ^= true;
    m_weaponComponent->PlayShootSound();
    m_weaponComponent->PlayMuzzleEffect();
    m_weaponComponent->PlayShellEffect();
    m_unk_34 = 0;
}

void RemotePlayerComponent::ChangeWeapon()
{
    m_playerAnimationComponent->TorsoAnimStart("mc_weapon_change", false, 1.0f, 300);
    if (m_weaponComponent) {
        m_weaponComponent->m_gameObject = IComponent::m_gameObject;
        m_weaponComponent->StopPlayingShootSound(true);
    }
}

void RemotePlayerComponent::ReInit()
{
    m_unk_38 = 0;
    m_unk_3C = 0;
    m_unk_40 = 0.0f;
    m_unk_44 = 0.0f;
    m_unk_48 = 0.0f;
    m_unk_4C = 0.0f;
    m_unk_50 = 0.0f;
    m_unk_54 = 0.0f;
    m_unk_58 = 0.0f;
    m_unk_5C = 0.0f;
    m_unk_60 = 0.0f;
    m_unk_64 = 0.0f;
    m_unk_68 = 0.0f;
    m_unk_6F = false;
    m_unk_70 = false;
    m_unk_71 = false;
    m_unk_72 = false;
    m_unk_73 = false;
    m_unk_74 = false;
    m_unk_6D = false;
    m_unk_6E = false;

    if (m_weaponComponent) {
        m_weaponComponent->m_gameObject = IComponent::m_gameObject;
        m_weaponComponent->StopPlayingShootSound(true);
    }
}

void RemotePlayerComponent::SpawnPlayer()
{
    int spawnPointRoom = m_unk_30;
    if (m_weaponComponent) {
        m_weaponComponent->m_gameObject = IComponent::m_gameObject;
        m_weaponComponent->StopPlayingShootSound(true);
    }

    CSpawnPointObject *spawnPoint =
        CLevel::GetLevel()->FindSpawnPointInRooms(spawnPointRoom);
    if (spawnPoint) {
        IComponent::m_gameObject->SetPosition(spawnPoint->m_unk_58);
        IComponent::m_gameObject->SetRotation(spawnPoint->m_unk_64);
        IComponent::m_gameObject->SetZone(spawnPoint->m_unk_CC);

        CZone *zone = spawnPoint->m_unk_CC;
        if (!CZonesManager::Singleton) {
            printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x56,
                   "../../src/Gameplay/Core/Zones/ZonesManager.h");
        }
        CZonesManager::Singleton->TeleportInZone(zone);
        m_unk_34 = 3000;
        return;
    }

    if (!IComponent::m_gameObject->m_unk_CC) {
        printf("assert %s failed(%d) %s\n", "m_pObject->GetZone()", 0x260,
               "/Developer/Gameloft/9mm/trunk/prj/MacOsx/../../src/Gameplay/Core/Components/Player/RemotePlayerComponent.cpp");
    }
}

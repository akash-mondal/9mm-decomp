#include "game/PlayerComponent.h"
#include "game/PlayerAnimationComponent.h"
#include "functions.h"
#include "globals.h"
#include "game/CLevel.h"
#include "game/CInteractiveComponent.h"
#include "game/CWeaponManager.h"
#include "game/CGameCamera.h"
#include "game/Application.h"
#include "game/CGameObject.h"
#include "game/CSpawnPointObject.h"
#include "game/CZone.h"

bool PlayerComponent::IsChangingWeapons()
{
    PlayerAnimationComponent *playerAnimationComponent = m_playerAnimationComponent;
    return !playerAnimationComponent->TorsoAnimFinished();
}

void PlayerComponent::SetWeaponVisible(bool value)
{
    CLevel::GetLevel()->m_weaponManager->SetWeaponVisible(value);
}

void PlayerComponent::ForceWalk(bool enabled)
{
    m_unk_3B0 = enabled;
    CLevel::GetLevel()->m_weaponManager->SetWeaponVisible(!enabled);
}

void PlayerComponent::ReInit()
{
    SetSprinting(0, 0);
    m_unk_415 = 0;
}

void PlayerComponent::Interact()
{
    int number = m_unk_1B4;
    if (number) {
        if (!*reinterpret_cast<int *>(number + 0x110)) {
            printf("assert %s failed(%d) %s\n", "m_pObjToInteract->m_InteractiveComponent && \"Object has no interactive Component !!!\"", 0xb8e, "/Developer/Gameloft/9mm/trunk/prj/MacOsx/../../src/Gameplay/Core/Components/Player/PlayerComponent.cpp");
            number = m_unk_1B4;
        }
        (*reinterpret_cast<CInteractiveComponent **>(number + 0x110))->Interact(m_gameObject);
    }
}

void PlayerComponent::SwitchToWeapon(int value, bool enabled)
{
    CWeaponManager *weaponManager;
    if (enabled) {
        weaponManager = CLevel::GetLevel()->m_weaponManager;
        m_unk_48C = weaponManager->GetCurrentWeaponType();
    } else {
        m_unk_48C = 0;
    }
    weaponManager = CLevel::GetLevel()->m_weaponManager;
    if (weaponManager->GetCurrentWeaponType() != value) {
        CLevel::GetLevel()->m_weaponManager->RequestSwitchWeaponToType(value);
        m_playerAnimationComponent->SetCurrentWeaponAnimationGroup(value);
    }
}

bool PlayerComponent::SaveGame(CSpawnPointObject *spawnPointObject)
{
    int number;
    CGameObject *gameObject = m_gameObject;
    if (!gameObject->IsDead() && (spawnPointObject != 0 || (spawnPointObject = reinterpret_cast<CZone **>(m_gameObject)[0x33]->FindFirstSpawnPointEnabled()) != 0) && (number = spawnPointObject->m_unk_54) != -1) {
        CLevel::GetLevel()->m_unk_84 = number;
        Application::GetInstance()->Save(0);
    }
    return 0;
}

bool PlayerComponent::DeathFinished()
{
    bool ok;
    PlayerAnimationComponent *playerAnimationComponent;
    if (m_unk_180 != 10 || (playerAnimationComponent = m_playerAnimationComponent, (ok = 1, !playerAnimationComponent->CommonAnimFinished()))) {
        ok = 0;
    }
    CGameCamera *gameCamera = m_gameCamera;
    bool ok2 = 1;
    if (gameCamera) {
        ok2 = gameCamera->GetCameraState() != 3;
    }
    bool ok3 = ok ? ok2 : 0;
    return ok3;
}

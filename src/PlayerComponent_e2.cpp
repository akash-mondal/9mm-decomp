#include "game/PlayerComponent.h"
#include "functions.h"
#include "globals.h"
#include "game/CLevel.h"
#include "game/CWeaponManager.h"
#include "game/PlayerAnimationComponent.h"
#include "game/FlashManager.h"
#include "Menus/HudState.h"
#include "game/FlashJoystick.h"
#include "game/CGameObject.h"

void PlayerComponent::SetAutoSprint(bool value)
{
    if (m_unk_3B3 && !value) {
        m_isSprinting = 0;
    }
    m_unk_3B3 = value;
}

void PlayerComponent::SetAutoRun(bool value)
{
    m_autoRun = value;
}

void PlayerComponent::RequestReloadAnimation(bool enabled)
{
    if (!m_unk_1D6) {
        m_unk_1E0 = enabled;
    }
}

bool PlayerComponent::WasSprinting()
{
    return m_unk_46A;
}

bool PlayerComponent::IsSprinting()
{
    return m_isSprinting;
}

bool PlayerComponent::ShootAnimRunning()
{
    PlayerAnimationComponent *playerAnimationComponent = m_playerAnimationComponent;
    return playerAnimationComponent->ShootAnimRunning();
}

bool PlayerComponent::CurrentWeaponShotgun()
{
    CWeaponManager *weaponManager = CLevel::GetLevel()->m_weaponManager;
    return weaponManager->CurrentWeaponIsShotgun();
}

bool PlayerComponent::IsCrouching() const
{
    FlashManager *flashManager = FlashManager::GetInstance();
    if (!flashManager->GetHud()) {
        return 0;
    }
    Menus::HudState *hudState = static_cast<Menus::HudState *>(FlashManager::GetInstance()->GetHud());
    return hudState->IsCrouching();
}

void PlayerComponent::RequestAiming(int value)
{
    int *items = &m_unk_25C;
    if (m_unk_25C < value) {
        items = &value;
    }
    m_unk_25C = *items;
}

void PlayerComponent::ForceReleaseButtons()
{
    m_unk_29 = 0;
    SetSprinting(0, 0);
    FlashManager *flashManager = FlashManager::GetInstance();
    static_cast<Menus::HudState *>(flashManager->GetHud())->ReleaseSprintButton();
    Menus::HudState *hudState = static_cast<Menus::HudState *>(FlashManager::GetInstance()->GetHud());
    static_cast<FlashJoystick *>(hudState->GetButton(0))->ReturnToInitPos();
    m_unk_18 = 0.0f;
    m_unk_14 = 0.0f;
}

bool PlayerComponent::IsHeadButtTarget(CGameObject *gameObject)
{
    return !(m_unk_180 == 1) ? 0 : m_unk_1BC == gameObject;
}

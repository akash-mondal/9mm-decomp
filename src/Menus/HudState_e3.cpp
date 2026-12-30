#include "Menus/HudState.h"
#include "game/Application.h"
#include "game/CActorsCollisionComponent.h"
#include "game/CGameObject.h"
#include "game/CLevel.h"
#include "game/CStrings.h"
#include "game/FlashEventManager.h"
#include "game/FlashManager.h"
#include "game/InteractableText.h"
#include "game/PlayerComponent.h"
#include "game/StanceButton.h"
#include "game/VoxSoundManager.h"
#include "glitch/core/position2d.h"
#include "glitch/core/vector3d.h"

extern void GXCharToChar(char *, const char *, bool);
extern FlashEventManager *fn_0005468d();

namespace Menus {

namespace {

const int kWeaponSwitcherType = 3;
const int kCrouchingButtonType = 0x0D;
const int kTextHintButtonType = 0x0E;

}

void HudState::Show321(bool visible, const char *text)
{
    char converted[64];

    if (visible) {
        if (!text) {
            CStrings *strings = Application::GetInstance()->m_unk_44;
            GXCharToChar(converted, strings->m_unk_0 + strings->m_unk_4[0xA6], false);
            text = converted;
        }
        m_unk_A68.SetText(text, true);
        m_unk_A90.GotoFrame(1, true);
    }

    m_unk_A90.SetVisible(visible);
    m_unk_AB8.SetVisible(visible);
    m_unk_A68.SetVisible(visible);
}

void HudState::LostFocus()
{
    FlashManager::GetInstance()->SetVisible("btn_crane_up", false, false);
    FlashManager::GetInstance()->SetVisible("btn_crane_down", false, false);
    FlashManager::GetInstance()->SetVisible("btn_crane_left", false, false);
    FlashManager::GetInstance()->SetVisible("btn_crane_right", false, false);

    if (CLevel::GetLevel())
        CLevel::GetLevel()->SetRestarting(false);

    MenuState::LostFocus();
    m_unk_B80 = false;
    fn_0005468d()->RemoveAllObjects();
    fn_0005468d()->SetHandler(0);
}

void HudState::HideDialog()
{
    FlashManager::GetInstance()->SetVisible("txt_bgspot_down", false, false);
    m_unk_AE0.SetVisible(false);
    m_unk_AE0.SetText("", true);
    m_unk_B08.SetVisible(false);
    m_unk_B08.SetText("", false);
    m_unk_B30.SetVisible(false);
}

void HudState::ShowQuickHint(const char *text)
{
    FlashManager::GetInstance()->SetText("txt_objective", text, true);
    FlashManager::GetInstance()->SetVisible("objective_anim", true, false);
    FlashManager::GetInstance()->GotoFrame("objective_anim", 0, true);
}

void HudState::ReleaseSprintButton()
{
    FlashManager::GetInstance()->SetVisible("sprint_border", false, false);
}

__attribute__((optnone)) void HudState::SetLoadedInterfacePositions()
{
    std::vector<glitch::core::position2d<int> > positions =
        CLevel::GetLevel()->m_unk_324;
    std::vector<FlashEventableObject *> buttons =
        FlashManager::GetInstance()->m_unk_20C;

    if (positions.size() != buttons.size())
        return;

    for (size_t index = 0; index < positions.size(); ++index) {
        const glitch::core::position2d<int> &position = positions[index];
        if (!position.X || !position.Y)
            continue;

        int buttonType = buttons[index]->m_unk_8;
        FlashManager::GetInstance()->SetCustomButtonPosition(
            position.X, position.Y, buttonType);
    }
}

void HudState::HideAll()
{
    HideQuickHint();
    m_unk_DA = true;
    m_pickableNotifier.Enable(false);

    for (unsigned int index = 0; index < m_unk_5C.size(); ++index) {
        FlashEventableObject *button = m_unk_5C[index];
        if (button->m_unk_8 == 2 || button->m_unk_8 == kTextHintButtonType) {
            m_unk_408.push_back(index);
        } else if (button->m_unk_4 != FlashEventableObject::E_STATE_4) {
            button->SetVisible(false);
            m_unk_408.push_back(index);
        }
    }

    m_uiHint.HideAll();
    m_hudRadar.HideAll();
}

void HudState::SlomoButtonShouldInteract(bool shouldInteract)
{
    m_unk_DD = shouldInteract;
    m_uiHint.ShowUIHint(5, shouldInteract);
}

FlashEventableObject *HudState::GetWeaponSwitcher()
{
    for (unsigned int index = 0; index < m_unk_5C.size(); ++index) {
        FlashEventableObject *button = m_unk_5C[index];
        if (button->m_unk_8 == kWeaponSwitcherType)
            return button;
    }
    return 0;
}

__attribute__((optimize("O0"))) void HudState::HideTextHint()
{
    for (unsigned int index = 0; index < m_unk_5C.size(); ++index) {
        FlashEventableObject *button = m_unk_5C[index];
        if (button->m_unk_8 == kTextHintButtonType) {
            button->SetVisible(false);
            return;
        }
    }
}

__attribute__((optimize("O0"))) void HudState::ShowAll()
{
    m_unk_DA = false;
    m_pickableNotifier.Enable(true);

    for (unsigned int index = 0; index < m_unk_408.size(); ++index) {
        int buttonId = m_unk_408[index];
        int buttonType = m_unk_5C.at(buttonId)->m_unk_8;
        if ((buttonType != 0x10 && buttonType != 0x11 || m_unk_DB) &&
            (buttonType != 0x0C || !m_unk_DB)) {
            m_unk_5C.at(m_unk_408[index])->SetVisible(true);
        }
    }

    m_hudRadar.ShowAll();
    m_unk_408.clear();
    HideTextHint();
}

void HudState::ShowTextHint(const char *text, bool flag1, bool flag2)
{
    glitch::core::vector3df soundPosition(0.0f, 0.0f, 0.0f);
    if (VoxSoundManager::Singleton == 0) {
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 61,
               "../../src/IO/Audio/VoxSoundManager.h");
    }
    VoxSoundManager::Singleton->Play("sfx_hint_panel", soundPosition, 0, false);

    InteractableText *textHint = 0;
    for (unsigned int index = 0; index < m_unk_5C.size(); ++index) {
        FlashEventableObject *candidate = m_unk_5C[index];
        if (candidate->m_unk_8 == kTextHintButtonType) {
            textHint = static_cast<InteractableText *>(candidate);
            break;
        }
    }

    textHint->SetText(text, flag1, flag2);
    textHint->Show();
}

__attribute__((optimize("O0"))) void HudState::SetCrouching(bool crouching, bool animate)
{
    if (m_isCrouching == crouching)
        return;

    m_isCrouching = crouching;

    StanceButton *stanceButton = 0;
    const unsigned int buttonCount = m_unk_5C.size();
    for (unsigned int index = 0; index != buttonCount; ++index) {
        FlashEventableObject *candidate = m_unk_5C[index];
        if (candidate->m_unk_8 == kCrouchingButtonType) {
            stanceButton = static_cast<StanceButton *>(candidate);
            break;
        }
    }

    CLevel *level = CLevel::GetLevel();
    PlayerComponent *playerComponent = level->GetPlayerComponent();
    unsigned char isWatchingCinematic = playerComponent->IsWatchingCinematic();
    if (isWatchingCinematic)
        animate = false;

    stanceButton->SetCrouching(m_isCrouching, animate);

    bool isCrouching = m_isCrouching;
    level = CLevel::GetLevel();
    CGameObject *player = level->GetPlayer();
    CActorsCollisionComponent *collision = player->m_actorsCollisionComponent;
    collision->SetCrouching(isCrouching);
}

}

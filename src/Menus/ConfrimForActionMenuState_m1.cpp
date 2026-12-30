#include "Menus/ConfrimForActionMenuState.h"
#include "game/EvKeyboard.h"
#include "game/FlashButton.h"
#include "game/FlashCharacter.h"
#include "game/FlashEventManager.h"
#include "game/FlashManager.h"
#include "game/VoxSoundManager.h"

extern void fn_00443bc4(int level, const char *fmt, ...);
#define FLASH_DBG fn_00443bc4
extern FlashEventManager *fn_0005468d();

static VoxSoundManager *GetSoundManager()
{
    if (VoxSoundManager::Singleton == 0) {
        std::printf("assert %s failed(%d) %s\n", "0 != Singleton", 61,
                    "../../src/IO/Audio/VoxSoundManager.h");
    }
    return VoxSoundManager::Singleton;
}

namespace Menus {

void ConfrimForActionMenuState::SetConfirmActionType(int type)
{
    m_unk_C4 = type;
    m_unk_E0->SetVisible(false);
    m_unk_E4->SetVisible(false);
    m_unk_E8->SetVisible(false);
    m_unk_EC->SetVisible(false);

    if ((type >= 7 && type <= 12) ||
        type == 14 ||
        type == 21 || type == 22 || type == 23 || type == 24 ||
        type == 16 || type == 17 || type == 19 || type == 20 || type == 25) {
        m_unk_E8->SetVisible(true);
    } else if (type == 6) {
        m_unk_E8->SetVisible(false);
        m_unk_E0->SetVisible(false);
        m_unk_E4->SetVisible(false);
    } else if (type == 15) {
        FocusButton(0);
        m_unk_E0->SetVisible(true);
        m_unk_E4->SetVisible(true);
        m_unk_EC->SetVisible(true);
    } else {
        FocusButton(0);
        m_unk_E0->SetVisible(true);
        m_unk_E4->SetVisible(true);
    }
}

void ConfrimForActionMenuState::HandleKeyboardEvent(EvKeyboard *event)
{
    if (!event->m_pressed) {
        return;
    }

    switch (event->m_keycode) {
    case 0x26:
        GetSoundManager()->Play("sfx_tap_continue", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
        FocusUpperControl();
        break;
    case 0x28:
        GetSoundManager()->Play("sfx_tap_continue", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
        FocusLowerControl();
        break;
    case 0x27:
        GetSoundManager()->Play("sfx_tap_continue", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
        FocusRightControl();
        break;
    case 0x25:
        GetSoundManager()->Play("sfx_tap_continue", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
        FocusLeftControl();
        break;
    case 0x1b:
        if (m_unk_E4 != 0) {
            DoClickOnButton(m_unk_E4);
        }
        break;
    case 0x0d:
    case 0x20:
    {
        int focused = m_unk_A4;
        if (focused >= 0) {
            int count = m_unk_5C.size();
            if (focused <= count - 1) {
                if (count != 0) {
                    DoClickOnButton(m_unk_5C[focused]);
                }
            }
        }
        break;
    }
    }
}

void ConfrimForActionMenuState::HandleEvent(const SEventInfo &event)
{
    if (!m_eventInfo.m_unk_4 && event.m_unk_C == 2) {
        m_eventInfo = event;
    }
    m_eventInfo.m_unk_4 = 0;

    if (event.m_unk_C == 0) {
        FocusButtonById(event.m_unk_20);
        return;
    }
    if (event.m_unk_C != 2) {
        return;
    }

    switch (event.m_unk_20) {
    case 0xfb:
        FLASH_DBG(8, "CFA_BTN_YES");
        if (m_unk_C4 == 4 || m_unk_C4 == 5) {
            GetSoundManager()->Play("sfx_debrief_stat_confirm", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
        } else {
            GetSoundManager()->Play("sfx_menu_confirm", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
        }
        DetermineAndDoPropperAction(0);
        break;
    case 0xfc:
        FLASH_DBG(8, "CFA_BTN_NO");
        DetermineAndDoPropperAction(1);
        GetSoundManager()->Play("sfx_dealer_int_wrong_answer", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
        break;
    case 0xfd:
        FLASH_DBG(8, "CFA_BTN_OK");
        DetermineAndDoPropperAction(2);
        GetSoundManager()->Play("sfx_dealer_int_wrong_answer", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
        break;
    case 0xfe:
        FLASH_DBG(8, "CFA_BTN_LATER");
        DetermineAndDoPropperAction(3);
        GetSoundManager()->Play("sfx_dealer_int_wrong_answer", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
        break;
    default:
        break;
    }
}

void ConfrimForActionMenuState::GotFocus()
{
    MenuState::GotFocus();

    FlashManager *fm = FlashManager::GetInstance();
    fm->SetVisible("widgetIGM", true, false);
    fm->SetVisible("btn_igmback", false, false);
    fm->SetVisible("btn_maimmenu_igm", false, false);
    fm->SetVisible("btn_options", false, false);
    fm->SetVisible("btn_shop", false, false);
    fm->SetVisible("btn_resume", false, false);
    fm->SetVisible("btn_default", false, false);
    fm->SetVisible("btn_difficulty_select", false, false);

    m_flashCharacter->SetVisible(true);
    FlashManager::GetInstance()->SetVisible("mc_objectivesbg", false, false);
    ShowConfirmText();
    fn_0005468d()->SetHandler(this);
    FocusButton(0);
}

}

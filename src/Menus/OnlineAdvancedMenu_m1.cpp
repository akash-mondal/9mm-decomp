#include "Menus/OnlineAdvancedMenu.h"
#include "game/Application.h"
#include "game/CGameSettings.h"
#include "game/CStrings.h"
#include "game/EvKeyboard.h"
#include "game/FlashArrowMenu.h"
#include "game/FlashButton.h"
#include "game/FlashCharacter.h"
#include "game/FlashEventableObject.h"
#include "game/FlashEventManager.h"
#include "game/FlashManager.h"
#include "game/FlashMultiTextButton.h"
#include "game/MpManager.h"
#include "game/VoxSoundManager.h"
#include "glitch/core/vector3d.h"

extern void GXCharToChar(char *, const char *, bool);
extern FlashEventManager *fn_00172c50();
extern int BTN_LVL_VAL[5] __asm("__ZN12_GLOBAL__N_1L11BTN_LVL_VALE");

namespace Menus {

void OnlineAdvancedMenu::HandleKeyboardEvent(EvKeyboard *event)
{
    if (!event->m_pressed)
        return;

    switch (event->m_keycode) {
    case 13:
    case 32: {
        int focused = m_unk_A4;
        if (focused < 0 || focused >= static_cast<int>(m_unk_5C.size()))
            return;

        FlashEventableObject *object = m_unk_5C[focused];
        if (object->m_unk_C != 0xc) {
            DoClickOnButton(object);
            return;
        }

        glitch::core::vector3df soundPos = { 0.0f, 0.0f, 0.0f };
        if (!VoxSoundManager::Singleton)
            printf("assert %s failed(%d) %s\n", "0 != Singleton", 61,
                   "../../src/IO/Audio/VoxSoundManager.h");
        VoxSoundManager::Singleton->Play("sfx_menu_confirm", soundPos, 0, false);

        bool enabled;
        if (m_unk_FC) {
            m_unk_FC = false;
            enabled = true;
        } else {
            m_unk_FC = true;
            m_unk_110->GotoFrame("start", true);
            enabled = false;
        }
        SetEnabledOtherObjects(m_unk_A4, enabled);
        return;
    }
    case 27:
        if (m_unk_FC) {
            glitch::core::vector3df soundPos = { 0.0f, 0.0f, 0.0f };
            if (!VoxSoundManager::Singleton)
                printf("assert %s failed(%d) %s\n", "0 != Singleton", 61,
                       "../../src/IO/Audio/VoxSoundManager.h");
            VoxSoundManager::Singleton->Play("sfx_tap_continue", soundPos, 0, false);
            SetEnabledOtherObjects(m_unk_A4, true);
            m_unk_FC = false;
            m_unk_10C = 0;
            return;
        }
        if (!m_flashEventableObject)
            return;
        DoClickOnButton(m_flashEventableObject);
        return;
    case 37:
        if (!m_unk_FC) {
            glitch::core::vector3df soundPos = { 0.0f, 0.0f, 0.0f };
            if (!VoxSoundManager::Singleton)
                printf("assert %s failed(%d) %s\n", "0 != Singleton", 61,
                       "../../src/IO/Audio/VoxSoundManager.h");
            VoxSoundManager::Singleton->Play("sfx_tap_continue", soundPos, 0, false);
            FocusLeftControl();
            return;
        }
        m_unk_10C = 1;
        DoClickOnButton(fn_00172c50()->GetObject(0x1f1));
        return;
    case 38: {
        if (m_unk_FC)
            return;
        glitch::core::vector3df soundPosUp = { 0.0f, 0.0f, 0.0f };
        if (!VoxSoundManager::Singleton)
            printf("assert %s failed(%d) %s\n", "0 != Singleton", 61,
                   "../../src/IO/Audio/VoxSoundManager.h");
        VoxSoundManager::Singleton->Play("sfx_tap_continue", soundPosUp, 0, false);
        FocusUpperControl();
        return;
    }
    case 39:
        if (!m_unk_FC) {
            glitch::core::vector3df soundPosRight = { 0.0f, 0.0f, 0.0f };
            if (!VoxSoundManager::Singleton)
                printf("assert %s failed(%d) %s\n", "0 != Singleton", 61,
                       "../../src/IO/Audio/VoxSoundManager.h");
            VoxSoundManager::Singleton->Play("sfx_tap_continue", soundPosRight, 0, false);
            FocusRightControl();
            return;
        }
        m_unk_10C = 1;
        DoClickOnButton(fn_00172c50()->GetObject(0x1f0));
        return;
    case 40: {
        if (m_unk_FC)
            return;
        glitch::core::vector3df soundPosDown = { 0.0f, 0.0f, 0.0f };
        if (!VoxSoundManager::Singleton)
            printf("assert %s failed(%d) %s\n", "0 != Singleton", 61,
                   "../../src/IO/Audio/VoxSoundManager.h");
        VoxSoundManager::Singleton->Play("sfx_tap_continue", soundPosDown, 0, false);
        FocusLowerControl();
        return;
    }
    default:
        return;
    }
}

void OnlineAdvancedMenu::GotFocus()
{
    MenuState::GotFocus();
    m_unk_C8 = 1;
    FlashManager::GetInstance();
    fn_00172c50()->SetHandler(this);

    for (unsigned int index = 0; index < m_unk_5C.size(); ++index) {
        FlashEventableObject *object = m_unk_5C[index];
        if (object->m_unk_C == 0xc) {
            FlashArrowMenu *menu = static_cast<FlashArrowMenu *>(object);
            menu->AddMenuBtnsForEvents();
            m_unk_CC = static_cast<int>(index);
            SetLevelNameField(BTN_LVL_VAL[menu->GetCurrentMenuIndex()]);
            menu->RefreshMenuButtons();
        }

        object = m_unk_5C[index];
        if (object->m_unk_8 == 0x1f2) {
            ShowGameTypeIcons(static_cast<FlashMultiTextButton *>(object)->GetContentIndex());
            m_unk_5C[index]->SetState(0);
        } else if (object->m_unk_8 == 0x1f8) {
            static_cast<FlashButton *>(object)->SetVisible(false);
            static_cast<FlashButton *>(m_unk_5C[index])->SetEnable(false);
        } else {
            object->SetState(0);
        }
    }

    if (!m_unk_D0)
        m_unk_D4.SetVisible(false);

    CStrings *strings = Application::GetInstance()->m_unk_44;
    char text[1024];
    GXCharToChar(text, strings->m_unk_0 + strings->m_unk_4[0xcb8 / 4], false);
    FlashManager::GetInstance()->SetText("txt_select_map_online", text, false);

    SetMultiplayerValues();

    if (!MpManager::Singleton)
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 110,
               "../../src/MultiplayerManager/MpManager.h");
    if (MpManager::Singleton->m_unk_4D9)
        EnableGameCustomization(false);

    if (Application::GetInstance()->m_unk_7C == 2) {
        FlashButton *button = static_cast<FlashButton *>(fn_00172c50()->GetObject(0x1fa));
        button->SetEnable(false);
        button->SetVisible(false);
    }

    if (!CGameSettings::Singleton)
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 53,
               "../../src/GameSettings.h");
    CGameSettings::Singleton->m_unk_68 = 0;

    m_unk_108 = 1;
    m_unk_100 = 9;
    m_unk_104 = 0;
    m_unk_10C = 0;
    m_unk_110->SetVisible(false);
}

}

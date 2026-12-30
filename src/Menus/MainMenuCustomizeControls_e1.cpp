#include "Menus/MainMenuCustomizeControls.h"
#include "game/Application.h"
#include "game/CGameSettings.h"
#include "game/CStrings.h"
#include "game/FlashEventableObject.h"
#include "game/FlashEventManager.h"
#include "game/FlashManager.h"
#include "game/GlobalEventManager.h"

extern void GXCharToChar(char *, const char *, bool);
extern void GetStringForKeycode(char *, int);
extern FlashEventManager *fn_000a1715();

namespace Menus {

MainMenuCustomizeControls::MainMenuCustomizeControls()
    : MenuState("MainMenuCustomizeControls")
{
}

MainMenuCustomizeControls::~MainMenuCustomizeControls()
{
}

bool MainMenuCustomizeControls::Notify(const MenuWidget *, int)
{
    return true;
}

bool MainMenuCustomizeControls::IsValidKeycode(int keycode) const
{
    if (keycode >= 'A' && keycode <= 'Z')
        return true;
    if (keycode >= '0' && keycode <= '9')
        return true;

    switch (keycode) {
    case 0x8b:
    case 0x8c:
    case 0x8d:
    case 0x8e:
    case 0x10:
    case 0x20:
    case 0x8f:
    case 0x90:
    case 3:
    case 0x0d:
    case 0x11:
    case 8:
    case 9:
    case 0xa6:
        return true;
    default:
        return false;
    }
}

void MainMenuCustomizeControls::FocusUpperControl()
{
    int current = m_unk_A4;
    if (current >= 1 && current <= 6) {
        FocusButton(current - 1);
        return;
    }
    if (current >= 8 && current <= 13) {
        FocusButton(current - 8);
        return;
    }
    if (current == 0 || current == 7) {
        FocusButton(14);
        return;
    }
    if (current == 16) {
        FocusButton(13);
        return;
    }
    if (current == 17)
        FocusButton(6);
}

void MainMenuCustomizeControls::FocusLowerControl()
{
    int current = m_unk_A4;
    if ((current >= 0 && current <= 5) || (current >= 7 && current <= 12)) {
        FocusButton(current + 1);
        return;
    }
    if (current == 6) {
        FocusButton(17);
        return;
    }
    if (current == 13) {
        FocusButton(16);
        return;
    }
    if (current == 14 || current == 15)
        FocusButton(7);
}

void MainMenuCustomizeControls::FocusRightControl()
{
    int current = m_unk_A4;
    if (current >= 0 && current <= 6) {
        FocusButton(current + 7);
        return;
    }
    if (current >= 7 && current <= 13) {
        FocusButton(current - 7);
        return;
    }

    switch (current) {
    case 14:
        FocusButton(15);
        break;
    case 15:
        FocusButton(14);
        break;
    case 16:
        FocusButton(17);
        break;
    case 17:
        FocusButton(16);
        break;
    }
}

void MainMenuCustomizeControls::FocusLeftControl()
{
    FocusRightControl();
}

void MainMenuCustomizeControls::UpdateButtonText(int index, const char *text)
{
    char keyName[32] = "";
    int keycode = m_unk_104[index];

    if (text) {
        FlashManager::GetInstance()->SetText(m_unk_C8[index], text, false);
    } else {
        GetStringForKeycode(keyName, keycode);
        FlashManager::GetInstance()->SetText(m_unk_C8[index], keyName, false);
        FlashManager::GetInstance()->SetVisible(m_unk_C8[index], true, false);
    }
}

void MainMenuCustomizeControls::Load()
{
    if (!CGameSettings::Singleton) {
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x35,
               "../../src/GameSettings.h");
    }

    CGameSettings *settings = CGameSettings::Singleton;
    m_unk_104[0] = settings->m_unk_4F0;
    m_unk_104[1] = settings->m_unk_4F4;
    m_unk_104[2] = settings->m_unk_4F8;
    m_unk_104[3] = settings->m_unk_4FC;
    m_unk_104[4] = settings->m_unk_500;
    m_unk_104[5] = settings->m_unk_504;
    m_unk_104[6] = settings->m_unk_508;
    m_unk_104[7] = settings->m_unk_50C;
    m_unk_104[8] = settings->m_unk_510;
    m_unk_104[9] = settings->m_unk_514;
    m_unk_104[10] = settings->m_unk_518;
    m_unk_104[11] = settings->m_unk_51C;
    m_unk_104[12] = settings->m_unk_520;
    m_unk_104[13] = settings->m_unk_524;
    m_unk_104[14] = settings->m_unk_528;
}

void MainMenuCustomizeControls::Update()
{
    MenuState::Update();
}

void MainMenuCustomizeControls::LostFocus()
{
    MenuState::LostFocus();
    FlashManager::GetInstance()->SetVisible("txt_default", false, false);
    FlashManager::GetInstance()->SetVisible("btn_default", false, false);
    fn_000a1715()->RemoveAllObjects();
    fn_000a1715()->SetHandler(0);
}

int MainMenuCustomizeControls::EnterKeyMode()
{
    int selected = m_unk_104[15];
    if (selected != -1) {
        if (!GlobalEventManager::Singleton) {
            printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x6b,
                   "../../src/Gameplay/Core/EventsManager/EventManager.h");
        }
        GlobalEventManager::Singleton->attach(
            0, static_cast<IEventRecv *>(this));

        for (int index = 0; index < static_cast<int>(m_unk_5C.size()); ++index) {
            if (selected != index)
                m_unk_5C[index]->SetState(1);
        }

        m_unk_145 = true;
        UpdateButtonText(selected, "_");

        CStrings *strings = Application::GetInstance()->m_unk_44;
        char hint[512];
        GXCharToChar(hint, strings->m_unk_0 + strings->m_unk_4[0x564],
                     false);
        FlashManager::GetInstance()->SetText("txt_ck_hint", hint, false);
        FlashManager::GetInstance()->SetVisible("txt_ck_hint", true, false);
    }

    return 0;
}

}

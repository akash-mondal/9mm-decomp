#include "Menus/MainMenuCredits.h"
#include "game/Application.h"
#include "game/CGameSettings.h"
#include "game/EvKeyboard.h"
#include "game/FlashEventManager.h"
#include "game/FlashManager.h"
#include "game/GS_FlashMainMenu.h"
#include "game/VoxSoundManager.h"
#include "game/gxStateStack.h"
#include "glitch/core/vector3d.h"

int fn_00443bc4(int, char *, ...);
bool Is1024x768Res();

extern FlashEventManager *fn_0019e8a7();

namespace Menus {

bool MainMenuCredits::Notify(const MenuWidget *, int)
{
    return true;
}

void MainMenuCredits::HandleMouseMoveEvent(const SEventInfo &)
{
}

void MainMenuCredits::Update()
{
    MenuState::Update();

    int dt = Application::GetInstance()->m_unk_74;
    fn_00443bc4(8, "dt: %i", dt);

    if (!m_unk_29C) {
        m_unk_2A8 = (static_cast<float>(dt) / 1000.0f) *
                        static_cast<float>(m_unk_2AC) +
                    m_unk_2A8;
        if (m_unk_2A8 > static_cast<float>(m_unk_EC)) {
            m_unk_2A8 -= static_cast<float>(m_unk_EC);
        }
    }

    RefreshTextPositions();
}

void MainMenuCredits::HandleKeyboardEvent(EvKeyboard *event)
{
    if (event->m_pressed) {
        switch (event->m_keycode) {
        case 13:
        case 32:
            {
            int focusedButton = m_unk_A4;
            if (focusedButton >= 0 &&
                focusedButton <= static_cast<int>(m_unk_5C.size()) - 1 &&
                m_unk_5C.size() != 0) {
                DoClickOnButton(m_unk_5C[focusedButton]);
            }
            }
            break;
        case 27:
            if (m_flashEventableObject != NULL) {
                DoClickOnButton(m_flashEventableObject);
            }
            break;
        }
    }
}

void MainMenuCredits::LostFocus()
{
    MenuState::LostFocus();

    GS_FlashMainMenu *mainMenu = static_cast<GS_FlashMainMenu *>(
        Application::GetInstance()->m_gxStateStack.CurrentState());
    mainMenu->StartUpdateAndRender();

    FlashManager::GetInstance()->SetVisible("mc_lines", true, false);
    FlashManager::GetInstance()->SetVisible("mc_eagle", true, false);
    FlashManager::GetInstance()->SetVisible("mc_circle", true, false);

    m_unk_29C = false;
    m_unk_2A8 = 0.0f;

    fn_0019e8a7()->RemoveAllObjects();
    fn_0019e8a7()->SetHandler(NULL);
}

void MainMenuCredits::CalculateTextParameters()
{
    FlashManager *flash = FlashManager::GetInstance();
    int textTop = 0;
    int lineHeight = m_unk_C4;

    m_unk_CC.push_back(textTop);
    m_unk_D8.push_back(m_unk_C4);

    Is1024x768Res();
    float scale = 2.0f / flash->m_unk_B8;

    for (int i = 0; i < m_unk_FC; ++i) {
        textTop = textTop + lineHeight + m_unk_C8;
        m_unk_CC.push_back(textTop);

        flash->SetText("txt_field1", m_unk_2B8[i].c_str(), false);
        lineHeight = static_cast<int>(
            static_cast<float>(flash->GetTextHeight("txt_field1")) * scale);
        m_unk_D8.push_back(lineHeight);
    }

    m_unk_EC = m_unk_CC.back() + m_unk_D8.back();
}

void MainMenuCredits::EnableGoreMode()
{
    fn_00443bc4(8, "GORE MODE ENABLED!!!");

    glitch::core::vector3df soundPos = {0.0f, 0.0f, 0.0f};
    if (!VoxSoundManager::Singleton) {
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 61,
               "../../src/IO/Audio/VoxSoundManager.h");
    }
    VoxSoundManager::Singleton->Play("sfx_start_game", soundPos, 0, false);

    if (!CGameSettings::Singleton) {
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 53,
               "../../src/GameSettings.h");
    }
    CGameSettings::Singleton->m_unk_C = true;
}

MainMenuCredits::~MainMenuCredits()
{
}

MainMenuCredits::MainMenuCredits() : MenuState("")
{
}

}

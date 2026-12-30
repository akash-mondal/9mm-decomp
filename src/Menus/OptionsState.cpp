#include "Menus/OptionsState.h"
#include "game/Application.h"
#include "game/CGameProgress.h"
#include "game/CGameSettings.h"
#include "game/CStrings.h"
#include "game/FlashButton.h"
#include "game/FlashEventManager.h"
#include "game/FlashManager.h"
#include "game/VoxSoundManager.h"
#include "glitch/core/vector3d.h"

extern void FLASH_DBG(int, char *, ...);
extern void GXCharToChar(char *, const char *, bool);
extern void fn_00443bc4(int, char *, ...);
extern FlashEventManager *fn_0004874f();

namespace Menus {

void SetAlternativeTouchZone(FlashButton *, const char *);

bool OptionsState::Notify(const MenuWidget *, int)
{
    return false;
}

void OptionsState::ShowTexts(bool visible)
{
    FlashManager::GetInstance()->SetVisible("btn_lok_options_title", visible, false);
    for (unsigned int index = 0; index < m_unk_5C.size(); ++index)
        static_cast<FlashButton *>(m_unk_5C[index])->SetVisible(visible);
}

void OptionsState::LostFocus()
{
    m_unk_C0 = false;
    ShowTexts(false);
    fn_0004874f()->RemoveAllObjects();
    fn_0004874f()->SetHandler(0);
    m_unk_D1 = true;
}

void OptionsState::Update()
{
    MenuState::Update();
    if (m_unk_D0 && !WidgetAnimationPlaying())
        FlashManager::GetInstance()->PopMenu(false);
    if (m_unk_C0 && m_unk_D1 && !WidgetAnimationPlaying()) {
        ShowTexts(true);
        m_unk_D1 = false;
    }
}

void OptionsState::GotFocus()
{
    MenuState::GotFocus();
    ShowTexts(false);
    m_unk_D0 = false;
    FlashManager::GetInstance()->SetVisible("mc_logo", false, false);

    Application *application = Application::GetInstance();
    CStrings *strings = application->m_unk_44;
    char text[1024];
    GXCharToChar(text, strings->m_unk_0 + strings->m_unk_4[0x30a], false);
    const bool highlighted = application->m_unk_88 == 5;
    FlashManager::GetInstance()->SetText("txt_options_title", text, false, highlighted);
    FlashManager::GetInstance()->SetVisible("btn_lok_options_title", true, false);

    for (unsigned int index = 0; index < m_unk_5C.size(); ++index)
        fn_0004874f()->Add(m_unk_5C[index]);
    fn_0004874f()->SetHandler(this);
}

OptionsState::~OptionsState()
{
}

__attribute__((optnone)) OptionsState::OptionsState()
    : MenuState("OptionsMenu")
{
    m_unk_D0 = false;
    m_unk_D1 = true;
    m_unk_90.push_back(2);

    FlashButton *button = new FlashButton(
        "btn_lok_mm_language", 0x119, "txt_language", 0x84, true, false);
    SetAlternativeTouchZone(button, "language_hitzone");
    m_unk_5C.push_back(button);

    button = new FlashButton(
        "btn_lok_mm_controls", 0x125, "txt_controls", 0x300, true, false);
    SetAlternativeTouchZone(button, "controls_hitzone");
    m_unk_5C.push_back(button);

    button = new FlashButton(
        "btn_lok_mm_sounds", 0x126, "txt_sound", 0x80, false, false);
    SetAlternativeTouchZone(button, "sounds_hitzone");
    m_unk_5C.push_back(button);

    button = new FlashButton(
        "btn_lok_mm_advanced", 0x127, "txt_display", 0x550, true, false);
    SetAlternativeTouchZone(button, "advanced_hitzone");
    m_unk_5C.push_back(button);

    button = new FlashButton(
        "btn_lok_mm_help", 0x12f, "txt_help", 0x87, false, false);
    SetAlternativeTouchZone(button, "help_hitzone");
    m_unk_5C.push_back(button);

    m_unk_5C.push_back(new FlashButton("btn_cheat1", 0x114, 0, -1, false, false));
    m_unk_5C.push_back(new FlashButton("btn_cheat2", 0x115, 0, -1, false, false));
    m_unk_5C.push_back(new FlashButton("btn_back", 0x104, "txt_back", 0x54, false, false));
}

void OptionsState::HandleKeyboardEvent(EvKeyboard *event)
{
    MenuState::HandleKeyboardEvent(event);
}

void OptionsState::EnableCheats()
{
    fn_00443bc4(8, "CHEATS ENABLED!!!");

    glitch::core::vector3df soundPos(0.0f, 0.0f, 0.0f);
    if (!VoxSoundManager::Singleton)
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 61,
               "../../src/IO/Audio/VoxSoundManager.h");
    VoxSoundManager::Singleton->Play("sfx_start_game", soundPos, 0, false);

    if (!CGameSettings::Singleton)
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 53, "../../src/GameSettings.h");
    CGameSettings::Singleton->m_unk_62 = true;

    for (int index = 0; index < 12; ++index) {
        if (!CGameProgress::Singleton[0])
            printf("assert %s failed(%d) %s\n", "0 != Singleton", 27,
                   "../../src/GameProgress.h");
        if (index == 0)
            CGameProgress::Singleton[0]->m_unk_8 = true;
        else
            CGameProgress::Singleton[0]->pad_9[index - 1] = true;
    }
}

}

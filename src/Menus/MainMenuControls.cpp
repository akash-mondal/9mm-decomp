#include "glitch/ps/PSConstants.h"

#include "Menus/MainMenuSounds.h"

#include "Menus/MainMenuControls.h"

#include "game/Application.h"

#include "game/CGameSettings.h"

#include "game/CStrings.h"

#include "game/FlashButton.h"

#include "game/FlashEventManager.h"

#include "game/FlashManager.h"

#include "game/FlashSliderCopSt.h"

#include "game/FlashSwitchButtonCopSt.h"

#include "game/MenuWidget.h"

#include "game/VoxSoundManager.h"

#include "glitch/core/vector3d.h"

#include <cstdio>

void FLASH_DBG(int, char *, ...);

void GXCharToChar(char *, const char *, bool);

enum
{
    EVENT_SLIDE = 0,
    EVENT_CLICK = 2,

    SLIDER_MASTER = 341,
    SLIDER_SFX = 342,
    SLIDER_MUSIC = 343,
    SLIDER_VOICE = 344,
    BUTTON_MUSIC_BOX = 345,
    BUTTON_INVERT = 304,
    BUTTON_CROUCH = 305,
    BUTTON_SLOWMO = 306,
    BUTTON_GAMEPAD = 307,
    BUTTON_CUSTOMIZE = 308,
    BUTTON_DETECT_GAMEPAD = 326,
    BUTTON_SENSITIVITY = 340,
    BUTTON_ASSIST = 355,
    BUTTON_BACK = 260
};

#define VOICE_SAMPLE "vfx_level1_Kannon_14"


static const char *GetString(int id)
{
    CStrings *strings = Application::GetInstance()->m_unk_44;
    return strings->m_unk_0 + strings->m_unk_4[id];
}

static FlashEventManager *GetFlashEventManager()
{
    return FlashManager::GetInstance()->GetEvManager();
}

namespace Menus {
bool MainMenuControls::Notify(const MenuWidget *, int)
{
    return true;
}
}

namespace Menus {
bool MainMenuSounds::Notify(const MenuWidget *, int)
{
    return true;
}
}

namespace Menus {
void MainMenuSounds::Update()
{
    MenuState::Update();
}
}

namespace Menus {
void MainMenuControls::Update()
{
    MenuState::Update();
}
}

namespace Menus {
void MainMenuSounds::LostFocus()
{
    MenuState::LostFocus();
    GetFlashEventManager()->RemoveAllObjects();
    GetFlashEventManager()->SetHandler(NULL);
}
}

namespace Menus {
void MainMenuControls::LostFocus()
{
    MenuState::LostFocus();
    GetFlashEventManager()->RemoveAllObjects();
    GetFlashEventManager()->SetHandler(NULL);
}
}

namespace Menus {
MainMenuSounds::~MainMenuSounds()
{
}
}

namespace Menus {
MainMenuControls::~MainMenuControls()
{
}
}

namespace Menus {
MainMenuSounds::MainMenuSounds()
    : MenuState("MainMenuSounds")
{
    m_unk_90.push_back(16);

    m_unk_CC = new FlashSliderCopSt("btn_MM_mastervol_slider", "btn_MM_mastervol_slider_bg", "txt_MM_mastervol", SLIDER_MASTER, 0, 110);
    m_unk_5C.push_back(m_unk_CC);
    m_unk_D0 = new FlashSliderCopSt("btn_MM_sfxvol_slider", "btn_MM_sfxvol_slider_bg", "txt_MM_sfxvol", SLIDER_SFX, 0, 111);
    m_unk_5C.push_back(m_unk_D0);
    m_unk_D4 = new FlashSliderCopSt("btn_MM_musicvol_slider", "btn_MM_musicvol_slider_bg", "txt_MM_musicvol", SLIDER_MUSIC, 0, 112);
    m_unk_5C.push_back(m_unk_D4);
    m_unk_D8 = new FlashSliderCopSt("btn_MM_voicevol_slider", "btn_MM_voicevol_slider_bg", "txt_MM_voicevol", SLIDER_VOICE, 0, 1302);
    m_unk_5C.push_back(m_unk_D8);
    m_flashButton = new FlashButton("btn_back", BUTTON_BACK, "txt_back", 84, false, false);
    m_unk_5C.push_back(m_flashButton);
}
}

namespace Menus {
MainMenuControls::MainMenuControls()
    : MenuState("MainMenuControls")
{
    m_unk_90.push_back(15);

    m_unk_C4 = new FlashSwitchButtonCopSt(false, BUTTON_INVERT, "mc_invert_switchon", "mc_invert_switchoff", "mc_invert_switch_bg", "txt_invert", 744, 744, true);
    m_unk_5C.push_back(m_unk_C4);
    m_unk_C8 = new FlashSwitchButtonCopSt(false, BUTTON_ASSIST, "mc_assist_switchon", "mc_assist_switchoff", "mc_assist_switch_bg", "txt_assist", 742, 742, true);
    m_unk_5C.push_back(m_unk_C8);
    m_unk_CC = new FlashSwitchButtonCopSt(false, BUTTON_CROUCH, "mc_crouch_switchon", "mc_crouch_switchoff", "mc_crouch_switch_bg", "txt_sw_crouch", 751, 751, false);
    m_unk_5C.push_back(m_unk_CC);
    m_unk_D0 = new FlashSwitchButtonCopSt(false, BUTTON_SLOWMO, "mc_slowmo_switchon", "mc_slowmo_switchoff", "mc_slowmo_switch_bg", "txt_sw_slowmo", 1366, 1366, false);
    m_unk_5C.push_back(m_unk_D0);
    m_unk_DC = new FlashSwitchButtonCopSt(false, BUTTON_GAMEPAD, "mc_gamepad_switchon", "mc_gamepad_switchoff", "mc_gamepad_switch_bg", "txt_sw_gamepad", 1358, 1358, true);
    m_unk_5C.push_back(m_unk_DC);
    m_flashSliderCopSt = new FlashSliderCopSt("btn_sensitivity_slider", "btn_sensitivity_slider_bg", "txt_sensitivity", BUTTON_SENSITIVITY, 0, 746);
    m_unk_5C.push_back(m_flashSliderCopSt);
    m_unk_D4 = new FlashButton("btn_customcontrols", BUTTON_CUSTOMIZE, "txt_customcontrols", 753, false, false);
    m_unk_5C.push_back(m_unk_D4);
    m_unk_D8 = new FlashButton("btn_detectgamepad", BUTTON_DETECT_GAMEPAD, "txt_detectgamepad", 1359, false, false);
    m_unk_5C.push_back(m_unk_D8);
    m_unk_E4 = new FlashButton("btn_back", BUTTON_BACK, "txt_back", 84, false, false);
    m_unk_5C.push_back(m_unk_E4);
}
}

namespace Menus {
void MainMenuControls::SetSensitivity(int x, int y)
{
    m_flashSliderCopSt->SetPos(x, y);
    float sensitivity = m_flashSliderCopSt->FloatValue();
    if (sensitivity < 0.05f)
        sensitivity = 0.05f;
    CGameSettings::GetInstance()->m_unk_54 = sensitivity;
}
}

namespace Menus {
void MainMenuControls::UpdateFocusedSlider(int, int x, int y)
{
    SetSensitivity(x, y);
}
}

namespace Menus {
void MainMenuControls::HandleEvent(const SEventInfo &event)
{
    if (m_eventInfo.m_unk_4 == 0 && event.m_unk_C == EVENT_CLICK)
        m_eventInfo = event;
    m_eventInfo.m_unk_4 = 0;

    if (event.m_unk_C == EVENT_SLIDE)
    {
        if (event.m_unk_20 == BUTTON_SENSITIVITY)
        {
            SetSensitivity(event.m_unk_18, event.m_unk_1C);
            m_unk_C4->SetEnable(false);
            m_unk_B8 = 1;
            m_unk_C8->SetEnable(false);
            m_unk_CC->SetEnable(false);
            m_unk_D0->SetEnable(false);
            m_unk_DC->SetEnable(false);
            m_unk_D8->SetEnable(false);
            m_unk_D4->SetEnable(false);
            m_unk_E4->SetEnable(false);
            m_unk_C1 = true;
        }
    }
    else if (event.m_unk_C == EVENT_CLICK)
    {
        if (m_unk_C1)
        {
            if (event.m_unk_20 == BUTTON_SENSITIVITY)
            {
                VoxSoundManager::GetInstance()->Play("sfx_menu_confirm", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
                SetSensitivity(event.m_unk_18, event.m_unk_1C);
            }
            m_unk_B8 = 0;
            m_unk_BC = -1;
            m_unk_E4->SetEnable(true);
            m_unk_C4->SetEnable(true);
            m_unk_C8->SetEnable(true);
            m_unk_CC->SetEnable(true);
            m_unk_D0->SetEnable(true);
            m_unk_DC->SetEnable(true);
            m_unk_D8->SetEnable(true);
            m_unk_D4->SetEnable(true);
            m_unk_C1 = false;
            return;
        }

        switch (event.m_unk_20)
        {
        case BUTTON_INVERT:
            VoxSoundManager::GetInstance()->Play("sfx_menu_confirm", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
            if (!m_unk_C4->IsOn())
            {
                CGameSettings::GetInstance()->m_unk_51 = true;
                m_unk_C4->SetSwitcherText(true);
            }
            else
            {
                CGameSettings::GetInstance()->m_unk_51 = false;
                m_unk_C4->SetSwitcherText(false);
            }
            break;

        case BUTTON_ASSIST:
            VoxSoundManager::GetInstance()->Play("sfx_menu_confirm", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
            if (!m_unk_C8->IsOn())
            {
                CGameSettings::GetInstance()->m_unk_1F = true;
                m_unk_C8->SetSwitcherText(true);
            }
            else
            {
                CGameSettings::GetInstance()->m_unk_1F = false;
                m_unk_C8->SetSwitcherText(false);
            }
            break;

        case BUTTON_CROUCH:
            VoxSoundManager::GetInstance()->Play("sfx_menu_confirm", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
            if (!m_unk_CC->IsOn())
            {
                CGameSettings::GetInstance()->m_unk_6C = true;
                m_unk_CC->SetSwitcherText(true);
                FlashManager::GetInstance()->SetText("txt_crouch_togglehold", m_unk_2E8, false);
            }
            else
            {
                CGameSettings::GetInstance()->m_unk_6C = false;
                m_unk_CC->SetSwitcherText(false);
                FlashManager::GetInstance()->SetText("txt_crouch_togglehold", m_unk_E8, false);
            }
            break;

        case BUTTON_SLOWMO:
            VoxSoundManager::GetInstance()->Play("sfx_menu_confirm", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
            if (!m_unk_D0->IsOn())
            {
                CGameSettings::GetInstance()->m_unk_6D = true;
                m_unk_D0->SetSwitcherText(true);
                FlashManager::GetInstance()->SetText("txt_slowmo_togglehold", m_unk_2E8, false);
            }
            else
            {
                CGameSettings::GetInstance()->m_unk_6D = false;
                m_unk_D0->SetSwitcherText(false);
                FlashManager::GetInstance()->SetText("txt_slowmo_togglehold", m_unk_E8, false);
            }
            break;

        case BUTTON_GAMEPAD:
            VoxSoundManager::GetInstance()->Play("sfx_menu_confirm", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
            if (!m_unk_DC->IsOn())
            {
                CGameSettings::GetInstance()->m_unk_75 = true;
                m_unk_DC->SetSwitcherText(true);
            }
            else
            {
                CGameSettings::GetInstance()->m_unk_75 = false;
                m_unk_DC->SetSwitcherText(false);
            }
            break;

        case BUTTON_CUSTOMIZE:
            if (Application::GetInstance()->CanUseGamepad())
                FlashManager::GetInstance()->PushMenu("CustomizeGamepad", false);
            else
                FlashManager::GetInstance()->PushMenu("MainMenuCustomizeControls", false);
            VoxSoundManager::GetInstance()->Play("sfx_menu_confirm", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
            break;

        case BUTTON_DETECT_GAMEPAD:
            FlashManager::GetInstance()->PushMenu("DetectGamepad", false);
            VoxSoundManager::GetInstance()->Play("sfx_menu_confirm", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
            break;

        case BUTTON_BACK:
            VoxSoundManager::GetInstance()->Play("sfx_menu_back", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
            FlashManager::GetInstance()->PopMenu(false);
            break;
        }
    }
}
}

namespace Menus {
void MainMenuControls::GotFocus()
{
    MenuState::GotFocus();

    char title[128];
    GXCharToChar(title, GetString(129), false);
    FlashManager::GetInstance()->SetText("txt_title_controls", title, false);
    FlashManager::GetInstance()->SetVisible("txt_title_controls", true, false);
    GXCharToChar(m_unk_E8, GetString(1416), false);
    GXCharToChar(m_unk_2E8, GetString(1415), false);

    m_unk_C4->On(CGameSettings::GetInstance()->m_unk_51);
    m_unk_C4->PrepSwitcher();
    m_unk_C8->On(CGameSettings::GetInstance()->m_unk_1F);
    m_unk_C8->PrepSwitcher();

    bool crouchToggles = CGameSettings::GetInstance()->m_unk_6C;
    m_unk_CC->On(crouchToggles);
    m_unk_CC->PrepSwitcher();
    if (crouchToggles)
        FlashManager::GetInstance()->SetText("txt_crouch_togglehold", m_unk_2E8, false);
    else
        FlashManager::GetInstance()->SetText("txt_crouch_togglehold", m_unk_E8, false);
    FlashManager::GetInstance()->SetVisible("txt_crouch_togglehold", true, false);

    bool slowmoToggles = CGameSettings::GetInstance()->m_unk_6D;
    m_unk_D0->On(slowmoToggles);
    m_unk_D0->PrepSwitcher();
    if (slowmoToggles)
        FlashManager::GetInstance()->SetText("txt_slowmo_togglehold", m_unk_2E8, false);
    else
        FlashManager::GetInstance()->SetText("txt_slowmo_togglehold", m_unk_E8, false);
    FlashManager::GetInstance()->SetVisible("txt_slowmo_togglehold", true, false);

    m_unk_DC->On(CGameSettings::GetInstance()->m_unk_75);
    m_unk_DC->PrepSwitcher();

    int sensitivity = static_cast<int>(100.0f * CGameSettings::GetInstance()->m_unk_54);
    if (sensitivity < 5.0f)
        sensitivity = 5;
    m_flashSliderCopSt->SetValue(sensitivity);
    m_flashSliderCopSt->UpdateSliderText();
    m_flashSliderCopSt->UpdateSliderPosition();

    GetFlashEventManager()->SetHandler(this);
}
}

namespace Menus {
void MainMenuSounds::SetVfxVolume(int x, int y)
{
    m_unk_D8->SetPos(x, y);
    CGameSettings::GetInstance()->m_unk_40 = m_unk_D8->FloatValue();
    VoxSoundManager::GetInstance()->SetVFXVolume(CGameSettings::GetInstance()->m_unk_40, 0.0f);
    FLASH_DBG(8, "vfx: %f", CGameSettings::GetInstance()->m_unk_40);
}
}

namespace Menus {
void MainMenuSounds::SetMusicVolume(int x, int y)
{
    m_unk_D4->SetPos(x, y);
    CGameSettings::GetInstance()->m_unk_38 = m_unk_D4->FloatValue();
    VoxSoundManager::GetInstance()->SetMusicVolume(CGameSettings::GetInstance()->m_unk_38, 0.0f);
    FLASH_DBG(8, "music: %f", CGameSettings::GetInstance()->m_unk_38);
}
}

namespace Menus {
void MainMenuSounds::SetSfxVolume(int x, int y)
{
    m_unk_D0->SetPos(x, y);
    CGameSettings::GetInstance()->m_unk_34 = m_unk_D0->FloatValue();
    VoxSoundManager::GetInstance()->SetSFXVolume(CGameSettings::GetInstance()->m_unk_34, 0.0f);
    FLASH_DBG(8, "sfx: %f", CGameSettings::GetInstance()->m_unk_34);
}
}

namespace Menus {
void MainMenuSounds::SetMasterVolume(int x, int y)
{
    m_unk_CC->SetPos(x, y);
    CGameSettings::GetInstance()->m_unk_3C = m_unk_CC->FloatValue();
    VoxSoundManager::GetInstance()->SetMasterVolume(CGameSettings::GetInstance()->m_unk_3C, 0.0f);
    FLASH_DBG(8, "master: %f", CGameSettings::GetInstance()->m_unk_3C);
}
}

namespace Menus {
void MainMenuSounds::UpdateFocusedSlider(int slider, int x, int y)
{
    if (slider == SLIDER_MASTER)
    {
        SetMasterVolume(x, y);
        VoxSoundManager::GetInstance()->Play("sfx_menu_confirm", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
    }
    else if (slider == SLIDER_SFX)
    {
        SetSfxVolume(x, y);
        VoxSoundManager::GetInstance()->Play("sfx_menu_confirm", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
    }
    else if (slider == SLIDER_MUSIC)
    {
        SetMusicVolume(x, y);
    }
    else if (slider == SLIDER_VOICE)
    {
        SetVfxVolume(x, y);
        if (VoxSoundManager::GetInstance()->IsPlaying(VOICE_SAMPLE))
            VoxSoundManager::GetInstance()->Stop(VOICE_SAMPLE, 0);
        VoxSoundManager::GetInstance()->Play(VOICE_SAMPLE, glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
    }
}
}

namespace Menus {
void MainMenuSounds::HandleEvent(const SEventInfo &event)
{
    if (m_eventInfo.m_unk_4 == 0 && event.m_unk_C == EVENT_CLICK)
        m_eventInfo = event;
    m_eventInfo.m_unk_4 = 0;

    if (event.m_unk_C == EVENT_SLIDE)
    {
        if (event.m_weaponSwitcher->m_unk_C != 10)
            return;

        if (event.m_unk_20 == SLIDER_MASTER)
        {
            SetMasterVolume(event.m_unk_18, event.m_unk_1C);
            m_unk_D0->SetEnable(false);
            m_unk_D4->SetEnable(false);
            m_unk_D8->SetEnable(false);
        }
        else if (event.m_unk_20 == SLIDER_SFX)
        {
            SetSfxVolume(event.m_unk_18, event.m_unk_1C);
            m_unk_CC->SetEnable(false);
            m_unk_D4->SetEnable(false);
            m_unk_D8->SetEnable(false);
        }
        else if (event.m_unk_20 == SLIDER_MUSIC)
        {
            SetMusicVolume(event.m_unk_18, event.m_unk_1C);
            m_unk_CC->SetEnable(false);
            m_unk_D0->SetEnable(false);
            m_unk_D8->SetEnable(false);
        }
        else if (event.m_unk_20 == SLIDER_VOICE)
        {
            SetVfxVolume(event.m_unk_18, event.m_unk_1C);
            m_unk_CC->SetEnable(false);
            m_unk_D0->SetEnable(false);
            m_unk_D4->SetEnable(false);
        }

        if (!m_unk_C1)
        {
            m_unk_B8 = 1;
            m_flashButton->SetEnable(false);
            m_unk_C1 = true;
        }
    }
    else if (event.m_unk_C == EVENT_CLICK)
    {
        if (m_unk_C1)
        {
            m_unk_B8 = 0;
            m_unk_BC = -1;
            m_flashButton->SetState(1);
            m_flashButton->SetState(0);
            m_unk_C1 = false;

            switch (event.m_unk_20)
            {
            case SLIDER_MASTER:
                VoxSoundManager::GetInstance()->Play("sfx_menu_confirm", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
                SetMasterVolume(event.m_unk_18, event.m_unk_1C);
                break;
            case SLIDER_SFX:
                VoxSoundManager::GetInstance()->Play("sfx_menu_confirm", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
                SetSfxVolume(event.m_unk_18, event.m_unk_1C);
                break;
            case SLIDER_MUSIC:
                SetMusicVolume(event.m_unk_18, event.m_unk_1C);
                break;
            case SLIDER_VOICE:
                if (VoxSoundManager::GetInstance()->IsPlaying(VOICE_SAMPLE))
                    VoxSoundManager::GetInstance()->Stop(VOICE_SAMPLE, 0);
                VoxSoundManager::GetInstance()->Play(VOICE_SAMPLE, glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
                SetVfxVolume(event.m_unk_18, event.m_unk_1C);
                break;
            }

            m_unk_CC->SetEnable(true);
            m_unk_D0->SetEnable(true);
            m_unk_D4->SetEnable(true);
            m_unk_D8->SetEnable(true);
            return;
        }

        switch (event.m_unk_20)
        {
        case BUTTON_BACK:
            FLASH_DBG(8, "BACK");
            VoxSoundManager::GetInstance()->Play("sfx_menu_back", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
            FlashManager::GetInstance()->PopMenu(false);
            CGameSettings::GetInstance()->Save();
            break;
        case BUTTON_MUSIC_BOX:
            FLASH_DBG(8, "BACK");
            FlashManager::GetInstance()->PushMenu("MainMenuMusicBox", false);
            break;
        }
    }
}
}

namespace Menus {
void MainMenuSounds::GotFocus()
{
    MenuState::GotFocus();
    FlashManager::GetInstance()->SetVisible("widgetIGM", true, false);

    char title[1024];
    GXCharToChar(title, GetString(128), false);
    FlashManager::GetInstance()->SetText("txt_title_sounds", title, false);
    FlashManager::GetInstance()->SetVisible("txt_title_sounds", true, false);

    m_unk_CC->SetValue(static_cast<int>(100.0f * CGameSettings::GetInstance()->m_unk_3C));
    m_unk_D0->SetValue(static_cast<int>(100.0f * CGameSettings::GetInstance()->m_unk_34));
    m_unk_D4->SetValue(static_cast<int>(100.0f * CGameSettings::GetInstance()->m_unk_38));
    m_unk_D8->SetValue(static_cast<int>(100.0f * CGameSettings::GetInstance()->m_unk_40));
    m_unk_CC->UpdateSliderText();
    m_unk_CC->UpdateSliderPosition();
    m_unk_D0->UpdateSliderText();
    m_unk_D0->UpdateSliderPosition();
    m_unk_D4->UpdateSliderText();
    m_unk_D4->UpdateSliderPosition();
    m_unk_D8->UpdateSliderText();
    m_unk_D8->UpdateSliderPosition();

    m_unk_C1 = false;
    GetFlashEventManager()->SetHandler(this);
}
}

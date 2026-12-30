#include "glitch/ps/PSConstants.h"

#include "Menus/IgmOptionsSound.h"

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

    SLIDER_MASTER = 29,
    SLIDER_SFX = 30,
    SLIDER_VOICE = 31,
    SLIDER_MUSIC = 32,
    BUTTON_MUSIC_BOX = 33,
    BUTTON_BACK = 20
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
bool IgmOptionsSound::Notify(const MenuWidget *, int)
{
    return true;
}
}

namespace Menus {
void IgmOptionsSound::Update()
{
    MenuState::Update();
}
}

namespace Menus {
void IgmOptionsSound::LostFocus()
{
    MenuState::LostFocus();
    GetFlashEventManager()->RemoveAllObjects();
    GetFlashEventManager()->SetHandler(NULL);
}
}

namespace Menus {
IgmOptionsSound::~IgmOptionsSound()
{
}
}

namespace Menus {
IgmOptionsSound::IgmOptionsSound()
    : MenuState("IgmOptionsSound")
{
    m_unk_90.push_back(10);

    m_unk_CC = new FlashSliderCopSt("btn_mastervol_slider", "btn_mastervol_slider_bg", "txt_mastervol", SLIDER_MASTER, 0, 110);
    m_unk_5C.push_back(m_unk_CC);
    m_unk_D0 = new FlashSliderCopSt("btn_sfxvol_slider", "btn_sfxvol_slider_bg", "txt_sfxvol", SLIDER_SFX, 0, 111);
    m_unk_5C.push_back(m_unk_D0);
    m_unk_D4 = new FlashSliderCopSt("btn_musicvol_slider", "btn_musicvol_slider_bg", "txt_musicvol", SLIDER_MUSIC, 0, 112);
    m_unk_5C.push_back(m_unk_D4);
    m_unk_D8 = new FlashSliderCopSt("btn_voicevol_slider", "btn_voicevol_slider_bg", "txt_voicevol", SLIDER_VOICE, 0, 1302);
    m_unk_5C.push_back(m_unk_D8);
    m_flashButton = new FlashButton("btn_igmback", BUTTON_BACK, "txt_back", 764, false, false);
    m_unk_5C.push_back(m_flashButton);
}
}

namespace Menus {
void IgmOptionsSound::SetMasterVolume(int x, int y)
{
    m_unk_CC->SetPos(x, y);
    CGameSettings::GetInstance()->m_unk_3C = m_unk_CC->FloatValue();
    VoxSoundManager::GetInstance()->SetMasterVolume(CGameSettings::GetInstance()->m_unk_3C, 0.0f);
    FLASH_DBG(8, "master: %f", CGameSettings::GetInstance()->m_unk_3C);
}
}

namespace Menus {
void IgmOptionsSound::GotFocus()
{
    MenuState::GotFocus();
    FlashManager::GetInstance()->SetVisible("widgetIGM", true, false);
    FlashManager::GetInstance()->SetVisible("btn_maimmenu_igm", false, false);

    char title[1024];
    GXCharToChar(title, GetString(128), false);
    FlashManager::GetInstance()->SetText("txt_title_sounds", title, false);
    FlashManager::GetInstance()->SetVisible("txt_title_sounds", true, false);

    m_unk_CC->SetValue(static_cast<int>(100.0f * CGameSettings::GetInstance()->m_unk_3C));
    m_unk_CC->UpdateSliderText();
    m_unk_CC->UpdateSliderPosition();
    m_unk_D0->SetValue(static_cast<int>(100.0f * CGameSettings::GetInstance()->m_unk_34));
    m_unk_D0->UpdateSliderText();
    m_unk_D0->UpdateSliderPosition();
    m_unk_D4->SetValue(static_cast<int>(100.0f * CGameSettings::GetInstance()->m_unk_38));
    m_unk_D4->UpdateSliderText();
    m_unk_D4->UpdateSliderPosition();
    m_unk_D8->SetValue(static_cast<int>(100.0f * CGameSettings::GetInstance()->m_unk_40));
    m_unk_D8->UpdateSliderText();
    m_unk_D8->UpdateSliderPosition();

    m_unk_C1 = false;
    GetFlashEventManager()->SetHandler(this);
}
}

namespace Menus {
void IgmOptionsSound::SetVfxVolume(int x, int y)
{
    m_unk_D8->SetPos(x, y);
    CGameSettings::GetInstance()->m_unk_40 = m_unk_D8->FloatValue();
    VoxSoundManager::GetInstance()->SetVFXVolume(CGameSettings::GetInstance()->m_unk_40, 0.0f);
    FLASH_DBG(8, "vfx: %f", CGameSettings::GetInstance()->m_unk_40);
}
}

namespace Menus {
void IgmOptionsSound::SetMusicVolume(int x, int y)
{
    m_unk_D4->SetPos(x, y);
    CGameSettings::GetInstance()->m_unk_38 = m_unk_D4->FloatValue();
    VoxSoundManager::GetInstance()->SetMusicVolume(CGameSettings::GetInstance()->m_unk_38, 0.0f);
    FLASH_DBG(8, "music: %f", CGameSettings::GetInstance()->m_unk_38);
}
}

namespace Menus {
void IgmOptionsSound::SetSfxVolume(int x, int y)
{
    m_unk_D0->SetPos(x, y);
    CGameSettings::GetInstance()->m_unk_34 = m_unk_D0->FloatValue();
    VoxSoundManager::GetInstance()->SetSFXVolume(CGameSettings::GetInstance()->m_unk_34, 0.0f);
    FLASH_DBG(8, "sfx: %f", CGameSettings::GetInstance()->m_unk_34);
}
}

namespace Menus {
void IgmOptionsSound::UpdateFocusedSlider(int slider, int x, int y)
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
void IgmOptionsSound::HandleEvent(const SEventInfo &event)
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
            if (!VoxSoundManager::GetInstance()->IsPlaying("m_audio_menu"))
                VoxSoundManager::GetInstance()->Play("m_audio_menu", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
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
            m_flashButton->SetEnable(true);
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
                VoxSoundManager::GetInstance()->Stop("m_audio_menu", 60);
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
        case BUTTON_MUSIC_BOX:
            FLASH_DBG(8, "IGM_MEDIA_BOX");
            VoxSoundManager::GetInstance()->Play("sfx_menu_confirm", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
            FlashManager::GetInstance()->PushMenu("IGM_MusicBox", false);
            break;
        case BUTTON_BACK:
            FLASH_DBG(8, "IGM_BACK");
            VoxSoundManager::GetInstance()->Play("sfx_dealer_int_wrong_answer", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
            FlashManager::GetInstance()->PopMenu(false);
            break;
        }
    }
}
}

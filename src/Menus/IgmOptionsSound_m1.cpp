#include "Menus/IgmOptionsSound.h"
#include "game/Application.h"
#include "game/CGameSettings.h"
#include "game/CStrings.h"
#include "game/FlashButton.h"
#include "game/FlashEventManager.h"
#include "game/FlashManager.h"
#include "game/FlashSliderCopSt.h"
#include "game/VoxSoundManager.h"
#include "glitch/core/vector3d.h"

extern void GXCharToChar(char*, const char*, bool);

extern "C" FlashEventManager *fn_00171673();

namespace Menus {

__attribute__((optnone)) IgmOptionsSound::IgmOptionsSound()
    : MenuState("IgmOptionsSound")
{
    m_unk_90.push_back(10);

    m_unk_CC = new FlashSliderCopSt("btn_mastervol_slider", "btn_mastervol_slider_bg", "txt_mastervol", 0x1d, 0, 0x6e);
    m_unk_5C.push_back(m_unk_CC);

    m_unk_D0 = new FlashSliderCopSt("btn_sfxvol_slider", "btn_sfxvol_slider_bg", "txt_sfxvol", 0x1e, 0, 0x6f);
    m_unk_5C.push_back(m_unk_D0);

    m_unk_D4 = new FlashSliderCopSt("btn_musicvol_slider", "btn_musicvol_slider_bg", "txt_musicvol", 0x20, 0, 0x70);
    m_unk_5C.push_back(m_unk_D4);

    m_unk_D8 = new FlashSliderCopSt("btn_voicevol_slider", "btn_voicevol_slider_bg", "txt_voicevol", 0x1f, 0, 0x516);
    m_unk_5C.push_back(m_unk_D8);

    m_flashButton = new FlashButton("btn_igmback", 0x14, "txt_back", 0x2fc, false, false);
    m_unk_5C.push_back(m_flashButton);
}

void IgmOptionsSound::GotFocus()
{
    MenuState::GotFocus();
    FlashManager::GetInstance()->SetVisible("widgetIGM", true, false);
    FlashManager::GetInstance()->SetVisible("btn_maimmenu_igm", false, false);

    char buffer[1024];
    CStrings *strings = Application::GetInstance()->m_unk_44;
    GXCharToChar(buffer, strings->m_unk_0 + strings->m_unk_4[0x200 / 4], false);
    FlashManager::GetInstance()->SetText("txt_title_sounds", buffer, false);
    FlashManager::GetInstance()->SetVisible("txt_title_sounds", true, false);

    if (!CGameSettings::Singleton) {
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 53, "../../src/GameSettings.h");
    }
    m_unk_CC->SetValue(static_cast<int>(100.0f * CGameSettings::Singleton->m_unk_3C));
    m_unk_CC->UpdateSliderText();
    m_unk_CC->UpdateSliderPosition();

    if (!CGameSettings::Singleton) {
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 53, "../../src/GameSettings.h");
    }
    m_unk_D0->SetValue(static_cast<int>(100.0f * CGameSettings::Singleton->m_unk_34));
    m_unk_D0->UpdateSliderText();
    m_unk_D0->UpdateSliderPosition();

    if (!CGameSettings::Singleton) {
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 53, "../../src/GameSettings.h");
    }
    m_unk_D4->SetValue(static_cast<int>(100.0f * CGameSettings::Singleton->m_unk_38));
    m_unk_D4->UpdateSliderText();
    m_unk_D4->UpdateSliderPosition();

    if (!CGameSettings::Singleton) {
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 53, "../../src/GameSettings.h");
    }
    m_unk_D8->SetValue(static_cast<int>(100.0f * CGameSettings::Singleton->m_unk_40));
    m_unk_D8->UpdateSliderText();
    m_unk_D8->UpdateSliderPosition();

    m_unk_C1 = false;
    fn_00171673()->SetHandler(this);
}

IgmOptionsSound::~IgmOptionsSound()
{
}

void IgmOptionsSound::UpdateFocusedSlider(int id, int arg2, int arg3)
{
    glitch::core::vector3df masterSoundPos;

    if (id == 0x1d) {
        SetMasterVolume(arg2, arg3);
        masterSoundPos.X = 0.0f;
        masterSoundPos.Y = 0.0f;
        masterSoundPos.Z = 0.0f;
        if (!VoxSoundManager::Singleton) {
            printf("assert %s failed(%d) %s\n", "0 != Singleton", 61, "../../src/IO/Audio/VoxSoundManager.h");
        }
        VoxSoundManager::Singleton->Play("sfx_menu_confirm", masterSoundPos, 0, false);
        return;
    }
    glitch::core::vector3df sfxSoundPos;
    if (id == 0x1e) {
        SetSfxVolume(arg2, arg3);
        sfxSoundPos.X = 0.0f;
        sfxSoundPos.Y = 0.0f;
        sfxSoundPos.Z = 0.0f;
        if (!VoxSoundManager::Singleton) {
            printf("assert %s failed(%d) %s\n", "0 != Singleton", 61, "../../src/IO/Audio/VoxSoundManager.h");
        }
        VoxSoundManager::Singleton->Play("sfx_menu_confirm", sfxSoundPos, 0, false);
        return;
    }
    if (id == 0x20) {
        SetMusicVolume(arg2, arg3);
        return;
    }
    glitch::core::vector3df vfxSoundPos;
    if (id == 0x1f) {
        SetVfxVolume(arg2, arg3);
        if (!VoxSoundManager::Singleton) {
            printf("assert %s failed(%d) %s\n", "0 != Singleton", 61, "../../src/IO/Audio/VoxSoundManager.h");
        }
        if (VoxSoundManager::Singleton->IsPlaying("vfx_level1_Kannon_14")) {
            if (!VoxSoundManager::Singleton) {
                printf("assert %s failed(%d) %s\n", "0 != Singleton", 61, "../../src/IO/Audio/VoxSoundManager.h");
            }
            VoxSoundManager::Singleton->Stop("vfx_level1_Kannon_14", 0);
        }
        vfxSoundPos.X = 0.0f;
        vfxSoundPos.Y = 0.0f;
        vfxSoundPos.Z = 0.0f;
        if (!VoxSoundManager::Singleton) {
            printf("assert %s failed(%d) %s\n", "0 != Singleton", 61, "../../src/IO/Audio/VoxSoundManager.h");
        }
        VoxSoundManager::Singleton->Play("vfx_level1_Kannon_14", vfxSoundPos, 0, false);
        return;
    }
}

}

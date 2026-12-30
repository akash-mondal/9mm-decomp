#include "Menus/MainMenuSounds.h"
#include "game/CGameSettings.h"
#include "game/FlashButton.h"
#include "game/FlashEventManager.h"
#include "game/FlashManager.h"
#include "game/FlashSliderCopSt.h"
#include "game/VoxSoundManager.h"

extern void fn_00443bc4(int, char *, ...);
extern FlashEventManager *fn_0017768d();

namespace Menus {

bool MainMenuSounds::Notify(const MenuWidget *, int)
{
    return true;
}

void MainMenuSounds::Update()
{
    MenuState::Update();
}

void MainMenuSounds::LostFocus()
{
    MenuState::LostFocus();
    fn_0017768d()->RemoveAllObjects();
    fn_0017768d()->SetHandler(0);
}

MainMenuSounds::~MainMenuSounds()
{
}

__attribute__((optnone)) MainMenuSounds::MainMenuSounds()
    : MenuState("MainMenuSounds")
{
    m_unk_90.push_back(10);

    m_unk_CC = new FlashSliderCopSt(
        "btn_MM_mastervol_slider", "btn_MM_mastervol_slider_bg", "txt_MM_mastervol", 0x155, 0, 0x6e);
    m_unk_5C.push_back(m_unk_CC);

    m_unk_D0 = new FlashSliderCopSt(
        "btn_MM_sfxvol_slider", "btn_MM_sfxvol_slider_bg", "txt_MM_sfxvol", 0x156, 0, 0x6f);
    m_unk_5C.push_back(m_unk_D0);

    m_unk_D4 = new FlashSliderCopSt(
        "btn_MM_musicvol_slider", "btn_MM_musicvol_slider_bg", "txt_MM_musicvol", 0x157, 0, 0x70);
    m_unk_5C.push_back(m_unk_D4);

    m_unk_D8 = new FlashSliderCopSt(
        "btn_MM_voicevol_slider", "btn_MM_voicevol_slider_bg", "txt_MM_voicevol", 0x158, 0, 0x516);
    m_unk_5C.push_back(m_unk_D8);

    m_flashButton = new FlashButton("btn_back", 0x104, "txt_back", 0x54, false, false);
    m_unk_5C.push_back(m_flashButton);
}

__attribute__((optnone, optimize("O0"))) void MainMenuSounds::SetVfxVolume(int arg1, int arg2)
{
    m_unk_D8->SetPos(arg1, arg2);

    if (!CGameSettings::Singleton) {
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 53, "../../src/GameSettings.h");
    }
    CGameSettings::Singleton->m_unk_40 = m_unk_D8->FloatValue();

    if (!CGameSettings::Singleton) {
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 53, "../../src/GameSettings.h");
    }
    if (!VoxSoundManager::Singleton) {
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 61, "../../src/IO/Audio/VoxSoundManager.h");
    }
    VoxSoundManager::Singleton->SetVFXVolume(CGameSettings::Singleton->m_unk_40, 0.0f);

    if (!CGameSettings::Singleton) {
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 53, "../../src/GameSettings.h");
    }
    fn_00443bc4(8, "vfx: %f", static_cast<double>(CGameSettings::Singleton->m_unk_40));
}

__attribute__((optnone)) void MainMenuSounds::SetMusicVolume(int arg1, int arg2)
{
    m_unk_D4->SetPos(arg1, arg2);

    if (!CGameSettings::Singleton) {
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 53, "../../src/GameSettings.h");
    }
    CGameSettings::Singleton->m_unk_38 = m_unk_D4->FloatValue();

    if (!CGameSettings::Singleton) {
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 53, "../../src/GameSettings.h");
    }
    if (!VoxSoundManager::Singleton) {
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 61, "../../src/IO/Audio/VoxSoundManager.h");
    }
    VoxSoundManager::Singleton->SetMusicVolume(CGameSettings::Singleton->m_unk_38, 0.0f);

    if (!CGameSettings::Singleton) {
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 53, "../../src/GameSettings.h");
    }
    fn_00443bc4(8, "music: %f", static_cast<double>(CGameSettings::Singleton->m_unk_38));
}

__attribute__((optnone)) void MainMenuSounds::SetSfxVolume(int arg1, int arg2)
{
    m_unk_D0->SetPos(arg1, arg2);

    if (!CGameSettings::Singleton) {
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 53, "../../src/GameSettings.h");
    }
    CGameSettings::Singleton->m_unk_34 = m_unk_D0->FloatValue();

    if (!CGameSettings::Singleton) {
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 53, "../../src/GameSettings.h");
    }
    if (!VoxSoundManager::Singleton) {
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 61, "../../src/IO/Audio/VoxSoundManager.h");
    }
    VoxSoundManager::Singleton->SetSFXVolume(CGameSettings::Singleton->m_unk_34, 0.0f);

    if (!CGameSettings::Singleton) {
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 53, "../../src/GameSettings.h");
    }
    fn_00443bc4(8, "sfx: %f", static_cast<double>(CGameSettings::Singleton->m_unk_34));
}

__attribute__((optnone)) void MainMenuSounds::SetMasterVolume(int arg1, int arg2)
{
    m_unk_CC->SetPos(arg1, arg2);

    if (!CGameSettings::Singleton) {
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 53, "../../src/GameSettings.h");
    }
    CGameSettings::Singleton->m_unk_3C = m_unk_CC->FloatValue();

    if (!CGameSettings::Singleton) {
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 53, "../../src/GameSettings.h");
    }
    if (!VoxSoundManager::Singleton) {
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 61, "../../src/IO/Audio/VoxSoundManager.h");
    }
    VoxSoundManager::Singleton->SetMasterVolume(CGameSettings::Singleton->m_unk_3C, 0.0f);

    if (!CGameSettings::Singleton) {
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 53, "../../src/GameSettings.h");
    }
    fn_00443bc4(8, "master: %f", static_cast<double>(CGameSettings::Singleton->m_unk_3C));
}

}

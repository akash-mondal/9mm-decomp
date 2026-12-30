#include "Menus/MainMenuSounds.h"
#include "game/Application.h"
#include "game/CGameSettings.h"
#include "game/CStrings.h"
#include "game/FlashEventManager.h"
#include "game/FlashManager.h"
#include "game/FlashSliderCopSt.h"
#include "game/VoxSoundManager.h"
#include "glitch/core/vector3d.h"
#include <cstdio>

extern void GXCharToChar(char *dst, const char *src, bool flag);
extern FlashEventManager *fn_0017768d(); // file-local GetFlashEventManager()

namespace Menus {

void MainMenuSounds::UpdateFocusedSlider(int sliderId, int x, int y)
{
    unsigned int storage[9];

    if (sliderId == 0x155) {
        SetMasterVolume(x, y);
        glitch::core::vector3df *masterZero =
            new (storage + 6) glitch::core::vector3df(0.0f, 0.0f, 0.0f);
        if (VoxSoundManager::Singleton == 0) {
            std::printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x3d,
                        "../../src/IO/Audio/VoxSoundManager.h");
        }
        VoxSoundManager::Singleton->Play("sfx_menu_confirm", *masterZero, 0, false);
        return;
    }
    if (sliderId == 0x156) {
        SetSfxVolume(x, y);
        glitch::core::vector3df *sfxZero =
            new (storage + 3) glitch::core::vector3df(0.0f, 0.0f, 0.0f);
        if (VoxSoundManager::Singleton == 0) {
            std::printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x3d,
                        "../../src/IO/Audio/VoxSoundManager.h");
        }
        VoxSoundManager::Singleton->Play("sfx_menu_confirm", *sfxZero, 0, false);
        return;
    }
    if (sliderId == 0x157) {
        SetMusicVolume(x, y);
        return;
    }
    if (sliderId == 0x158) {
        SetVfxVolume(x, y);
        if (VoxSoundManager::Singleton == 0) {
            std::printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x3d,
                        "../../src/IO/Audio/VoxSoundManager.h");
        }
        if (VoxSoundManager::Singleton->IsPlaying("vfx_level1_Kannon_14")) {
            if (VoxSoundManager::Singleton == 0) {
                std::printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x3d,
                            "../../src/IO/Audio/VoxSoundManager.h");
            }
            VoxSoundManager::Singleton->Stop("vfx_level1_Kannon_14", 0);
        }
        glitch::core::vector3df *vfxZero =
            new (storage) glitch::core::vector3df(0.0f, 0.0f, 0.0f);
        if (VoxSoundManager::Singleton == 0) {
            std::printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x3d,
                        "../../src/IO/Audio/VoxSoundManager.h");
        }
        VoxSoundManager::Singleton->Play("vfx_level1_Kannon_14", *vfxZero, 0, false);
    }
}

void MainMenuSounds::GotFocus()
{
    MenuState::GotFocus();

    FlashManager::GetInstance()->SetVisible("widgetIGM", true, false);

    CStrings *strings = Application::GetInstance()->m_unk_44;
    char title[1024];
    GXCharToChar(title, strings->m_unk_0 + strings->m_unk_4[0x200 / 4], false);
    FlashManager::GetInstance()->SetText("txt_title_sounds", title, false);
    FlashManager::GetInstance()->SetVisible("txt_title_sounds", true, false);

    if (!CGameSettings::Singleton) {
        std::printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x35, "../../src/GameSettings.h");
    }
    m_unk_CC->SetValue(static_cast<int>(CGameSettings::Singleton->m_unk_3C * 100.0f));

    if (!CGameSettings::Singleton) {
        std::printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x35, "../../src/GameSettings.h");
    }
    m_unk_D0->SetValue(static_cast<int>(CGameSettings::Singleton->m_unk_34 * 100.0f));

    if (!CGameSettings::Singleton) {
        std::printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x35, "../../src/GameSettings.h");
    }
    m_unk_D4->SetValue(static_cast<int>(CGameSettings::Singleton->m_unk_38 * 100.0f));

    if (!CGameSettings::Singleton) {
        std::printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x35, "../../src/GameSettings.h");
    }
    m_unk_D8->SetValue(static_cast<int>(CGameSettings::Singleton->m_unk_40 * 100.0f));

    m_unk_CC->UpdateSliderText();
    m_unk_CC->UpdateSliderPosition();
    m_unk_D0->UpdateSliderText();
    m_unk_D0->UpdateSliderPosition();
    m_unk_D4->UpdateSliderText();
    m_unk_D4->UpdateSliderPosition();
    m_unk_D8->UpdateSliderText();
    m_unk_D8->UpdateSliderPosition();

    m_unk_C1 = false;
    fn_0017768d()->SetHandler(this);
}

}

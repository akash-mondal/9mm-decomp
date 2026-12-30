#include "Menus/MultiplayerMenu.h"
#include "Menus/MainMenuConfirm.h"
#include "game/CGameSettings.h"
#include "game/FlashButton.h"
#include "game/FlashManager.h"
#include "game/MpManager.h"
#include "game/VoxSoundManager.h"
#include "glitch/core/vector3d.h"

extern "C" bool MP_IsWLanEnabled();
extern void fn_00443bc4(int, char *, ...);

namespace Menus {

inline __attribute__((used, noinline)) MultiplayerMenu::~MultiplayerMenu()
{
}

__attribute__((optnone)) MultiplayerMenu::MultiplayerMenu()
    : MenuState("MultiplayerMenu")
{
    m_unk_C1 = false;
    m_unk_C2 = true;
    m_unk_90.push_back(4);
    m_unk_5C.push_back(new FlashButton("btn_lok_online", 0x1a5, "txt_online", 0x322, false, false));
    m_unk_5C.push_back(new FlashButton("btn_lok_localwifi", 0x1c0, "txt_localwifi", 0xa0, false, false));
    m_unk_5C.push_back(new FlashButton("btn_back", 0x104, "txt_back", 0x2fc, false, false));
    FlashManager::GetInstance();
}

void MultiplayerMenu::HandleEvent(const SEventInfo &event)
{
    glitch::core::vector3df soundPosOnline;
    glitch::core::vector3df soundPosLocalWifi;
    glitch::core::vector3df soundPosLocalBt;
    glitch::core::vector3df soundPosBack;

    if (!m_eventInfo.m_unk_4 && event.m_unk_C == 2)
        m_eventInfo = event;

    if (!AllButtonsReady())
        return;

    m_eventInfo.m_unk_4 = 0;
    if (event.m_unk_C != 2)
        return;

    switch (event.m_unk_20) {
    case 0x1a5:
        if (MP_IsWLanEnabled()) {
            fn_00443bc4(8, "ONLINE");
            soundPosOnline.X = 0.0f;
            soundPosOnline.Y = 0.0f;
            soundPosOnline.Z = 0.0f;
            if (VoxSoundManager::Singleton == 0)
                printf("assert %s failed(%d) %s\n", "0 != Singleton", 61,
                       "../../src/IO/Audio/VoxSoundManager.h");
            VoxSoundManager::Singleton->Play("sfx_menu_confirm", soundPosOnline, 0, false);
            FlashManager::GetInstance()->PushMenu("OnlineLogin", false);
            if (CGameSettings::Singleton == 0)
                printf("assert %s failed(%d) %s\n", "0 != Singleton", 53,
                       "../../src/GameSettings.h");
            CGameSettings::Singleton->m_unk_4 = false;
            return;
        }
        FlashManager::GetInstance()->PushMenu("MainMenuConfirm", false);
        FlashManager::GetInstance()->ConfirmForActionMainMenu()->SetConfirmActionType(0x1d);
        FlashManager::GetInstance()->ConfirmForActionMainMenu()->ShowConfirmText();
        return;
    case 0x1c0:
        if (!MP_IsWLanEnabled()) {
            FlashManager::GetInstance()->PushMenu("MainMenuConfirm", false);
            FlashManager::GetInstance()->ConfirmForActionMainMenu()->SetConfirmActionType(0x1d);
            FlashManager::GetInstance()->ConfirmForActionMainMenu()->ShowConfirmText();
            return;
        }
        fn_00443bc4(8, "LOCAL_WIFI");
        soundPosLocalWifi.X = 0.0f;
        soundPosLocalWifi.Y = 0.0f;
        soundPosLocalWifi.Z = 0.0f;
        if (VoxSoundManager::Singleton == 0)
            printf("assert %s failed(%d) %s\n", "0 != Singleton", 61,
                   "../../src/IO/Audio/VoxSoundManager.h");
        VoxSoundManager::Singleton->Play("sfx_menu_confirm", soundPosLocalWifi, 0, false);
        if (MpManager::Singleton == 0)
            printf("assert %s failed(%d) %s\n", "0 != Singleton", 110,
                   "../../src/MultiplayerManager/MpManager.h");
        MpManager::Singleton->m_unk_0 = 2;
        FlashManager::GetInstance()->PushMenu("LocalGameMenu", false);
        if (CGameSettings::Singleton == 0)
            printf("assert %s failed(%d) %s\n", "0 != Singleton", 53,
                   "../../src/GameSettings.h");
        CGameSettings::Singleton->m_unk_4 = false;
        return;
    case 0x1c1: {
        fn_00443bc4(8, "LOCAL_BT");
        soundPosLocalBt.X = 0.0f;
        soundPosLocalBt.Y = 0.0f;
        soundPosLocalBt.Z = 0.0f;
        if (VoxSoundManager::Singleton == 0)
            printf("assert %s failed(%d) %s\n", "0 != Singleton", 61,
                   "../../src/IO/Audio/VoxSoundManager.h");
        VoxSoundManager::Singleton->Play("sfx_menu_confirm", soundPosLocalBt, 0, false);
        if (MpManager::Singleton == 0)
            printf("assert %s failed(%d) %s\n", "0 != Singleton", 110,
                   "../../src/MultiplayerManager/MpManager.h");
        MpManager::Singleton->m_unk_0 = 3;
        FlashManager::GetInstance()->PushMenu("LocalGameMenu", false);
        if (CGameSettings::Singleton == 0)
            printf("assert %s failed(%d) %s\n", "0 != Singleton", 53,
                   "../../src/GameSettings.h");
        CGameSettings::Singleton->m_unk_4 = false;
        return;
    }
    case 0x104: {
        fn_00443bc4(8, "BACK");
        soundPosBack.X = 0.0f;
        soundPosBack.Y = 0.0f;
        soundPosBack.Z = 0.0f;
        if (VoxSoundManager::Singleton == 0)
            printf("assert %s failed(%d) %s\n", "0 != Singleton", 61,
                   "../../src/IO/Audio/VoxSoundManager.h");
        VoxSoundManager::Singleton->Play("sfx_menu_back", soundPosBack, 0, false);
        if (MpManager::Singleton == 0)
            printf("assert %s failed(%d) %s\n", "0 != Singleton", 110,
                   "../../src/MultiplayerManager/MpManager.h");
        MpManager::Singleton->m_unk_0 = 0;
        ShowTexts(false);
        FlashManager::GetInstance()->GotoFrame("widgetMultiplayer", "fade_out", true);
        m_unk_C1 = true;
        return;
    }
    default:
        return;
    }
}

}

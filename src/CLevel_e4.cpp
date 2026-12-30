#include "game/CLevel.h"
#include "game/CLightComponent.h"
#include "functions.h"
#include "globals.h"
#include "game/FlashManager.h"
#include "Menus/HudState.h"
#include "game/VoxSoundManager.h"
#include "game/Application.h"
#include "game/CGameSettings.h"
#include "game/GS_MainMenuLoading.h"

void CLevel::addLight(CLightComponent *lightComponent)
{
    m_unk_244.push_back(lightComponent);
}

void CLevel::ShowInteractButton(bool enabled, int value)
{
    if (value == 2) {
        FlashManager *flashManager = FlashManager::GetInstance();
        static_cast<Menus::HudState *>(flashManager->GetHud())->SlomoButtonShouldInteract(enabled);
    }
}

void CLevel::StopCurrentMessage()
{
    VoxSoundManager **voxSoundManager = static_cast<VoxSoundManager **>(&VoxSoundManager::Singleton);
    char *text = const_cast<char *>(m_unk_38.c_str());
    if (!VoxSoundManager::Singleton) {
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x3d, "../../src/IO/Audio/VoxSoundManager.h");
    }
    (*voxSoundManager)->Stop(text, 0);
    FlashManager *flashManager = FlashManager::GetInstance();
    static_cast<Menus::HudState *>(flashManager->GetHud())->HideDialog();
}

void CLevel::HideMessages()
{
    FlashManager *flashManager = FlashManager::GetInstance();
    if (flashManager->GetHud()) {
        flashManager = FlashManager::GetInstance();
        static_cast<Menus::HudState *>(flashManager->GetHud())->HideTextHint();
        flashManager = FlashManager::GetInstance();
        static_cast<Menus::HudState *>(flashManager->GetHud())->HideDialog();
    }
    m_unk_120 = 0;
    m_unk_124 = 0;
}

void CLevel::QuitToMainMenu(bool enabled)
{
    Application::GetInstance()->m_gxStateStack.ClearStateStack();
    GS_MainMenuLoading *gS_MainMenuLoading = new GS_MainMenuLoading(0);
    Application::GetInstance()->m_gxStateStack.PushState(gS_MainMenuLoading);
    Application::GetInstance()->m_gxStateStack.ResetTouch();
    CGameSettings **gameSettings = static_cast<CGameSettings **>(&CGameSettings::Singleton);
    if (enabled) {
        if (!CGameSettings::Singleton) {
            printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x35, "../../src/GameSettings.h");
        }
        (*gameSettings)->m_unk_68 = 0;
    }
}

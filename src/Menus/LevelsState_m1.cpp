#include "Menus/LevelsState.h"
#include "game/Application.h"
#include "game/CArmorManager.h"
#include "game/CGameProgress.h"
#include "game/FlashButton.h"
#include "game/FlashManager.h"
#include "game/GS_Loading.h"
#include "game/RotateJoystick.h"
#include "game/VoxSoundManager.h"
#include "glitch/core/vector3d.h"

extern int g_ScreenW;
extern const char **GetLevelInfoSP(int);

namespace Menus {

void LevelsState::InitButtons()
{
    for (int index = 0; index < static_cast<int>(m_unk_10C.size()); ++index)
    {
        m_unk_5C.push_back(new FlashButton(m_unk_10C[index].c_str(), index + 0x197, NULL, -1, false, false));
    }

    m_unk_5C.push_back(new FlashButton("btn_arrow_lvls_left", 0x1a3, NULL, -1, false, false));
    m_unk_5C.push_back(new FlashButton("btn_arrow_lvls_right", 0x1a4, NULL, -1, false, false));
    m_unk_5C.push_back(new FlashButton("btn_back", 0x104, "txt_back", 0x54, false, false));
    m_unk_5C.push_back(new FlashButton("btn_unlock", 0x117, "txt_unlock_level", 800, false, false));
    m_unk_5C.push_back(new RotateJoystick());
}

void LevelsState::StartLevel(int level)
{
    const char **levelInfo = GetLevelInfoSP(level);
    if (!(*levelInfo)[0])
        return;

    CGameProgress *progress = CGameProgress::Singleton[0];
    if (!progress)
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 27, "../../src/GameProgress.h");

    const bool unlocked = level == 0 ? progress->m_unk_8 : progress->pad_9[level - 1];
    if (!unlocked)
        return;

    LostFocus();

    glitch::core::vector3df soundPos(0.0f, 0.0f, 0.0f);
    if (!VoxSoundManager::Singleton)
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 61, "../../src/IO/Audio/VoxSoundManager.h");
    VoxSoundManager::Singleton->Play("sfx_menu_confirm_level", soundPos, 0, false);

    GS_Loading *loading = new GS_Loading();
    loading->m_unk_18.assign(*GetLevelInfoSP(level));

    Application::GetInstance()->DeleteSaveGame();

    if (!CGameProgress::Singleton[0])
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 27, "../../src/GameProgress.h");
    CGameProgress::Singleton[0]->m_unk_0 = level;

    if (!CGameProgress::Singleton[0])
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 27, "../../src/GameProgress.h");
    CGameProgress::Singleton[0]->m_unk_4 = 0;

    if (!CGameProgress::Singleton[0])
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 27, "../../src/GameProgress.h");
    CGameProgress::Singleton[0]->Save();

    if (!CGameProgress::Singleton[0])
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 27, "../../src/GameProgress.h");
    CGameProgress::Singleton[0]->m_trophyManager.OnSpLevelStart();

    if (!CGameProgress::Singleton[0])
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 27, "../../src/GameProgress.h");
    CGameProgress::Singleton[0]->m_upgradesManager.m_armorManager->ActivateArmor(true);

    FlashManager::GetInstance()->PopAll();
    Application::GetInstance()->m_gxStateStack.ClearStateStack();
    Application::GetInstance()->m_gxStateStack.PushState(loading);
}

__attribute__((optnone)) LevelsState::LevelsState()
    : MenuState("LevelsMenu")
{
    m_unk_C4 = (g_ScreenW * 3) / 7;
    m_unk_F4 = 4;
    m_unk_F8 = false;
    m_unk_104 = 0;
    m_unk_108 = -1;
    m_unk_124 = false;
    m_unk_128 = -1;

    m_unk_90.push_back(3);

    char buttonName[16];
    char lockedButtonName[20];
    for (int level = 1; level < 13; ++level)
    {
        if (level < 10)
        {
            sprintf(buttonName, "btn_level0%d", level);
            sprintf(lockedButtonName, "btn_level0%d_lock", level);
        }
        else
        {
            sprintf(buttonName, "btn_level%d", level);
            sprintf(lockedButtonName, "btn_level%d_lock", level);
        }

        m_unk_10C.push_back(buttonName);
        m_unk_118.push_back(lockedButtonName);
    }

    m_eventInfo.m_unk_C = -1;
    InitButtons();
}

}

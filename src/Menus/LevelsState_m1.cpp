#include "game/LevelInfo.h"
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

namespace Menus {

void LevelsState::InitButtons()
{
    for (int index = 0; index != m_unk_10C.size(); ++index)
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
    LevelInfo *levelInfo = GetLevelInfoSP(level);
    if (!levelInfo->m_mapPath[0])
        return;

    if (!CGameProgress::GetInstance()->m_unk_8[level])
        return;

    LostFocus();

    glitch::core::vector3df soundPos(0.0f, 0.0f, 0.0f);
    VoxSoundManager::GetInstance()->Play("sfx_menu_confirm_level", soundPos, 0, false);

    GS_Loading *loading = new GS_Loading();
    loading->m_unk_18.assign(GetLevelInfoSP(level)->m_mapPath);

    Application::GetInstance()->DeleteSaveGame();

    CGameProgress::GetInstance()->m_unk_0 = level;
    CGameProgress::GetInstance()->m_unk_4 = 0;
    CGameProgress::GetInstance()->Save();
    CGameProgress::GetInstance()->m_trophyManager.OnSpLevelStart();
    CGameProgress::GetInstance()->m_upgradesManager.m_armorManager->ActivateArmor(true);

    FlashManager::GetInstance()->PopAll();
    Application::GetInstance()->m_gxStateStack.ClearStateStack();
    Application::GetInstance()->m_gxStateStack.PushState(loading);
}

LevelsState::LevelsState()
    : MenuState("LevelsMenu")
    , m_unk_C4((g_ScreenW * 3) / 7)
    , m_unk_F4(4)
    , m_unk_F8(false)
    , m_unk_104(0)
    , m_unk_108(-1)
    , m_unk_124(false)
    , m_unk_128(-1)
{
    m_unk_90.push_back(3);

    char buttonName[16];
    char lockedButtonName[20];
    std::vector<std::string> &lockedButtonNames = m_unk_118;
    std::vector<std::string> &buttonNames = m_unk_10C;
    for (int level = 1; level < 13; ++level)
    {
        if (level - 1 <= 8)
        {
            sprintf(buttonName, "btn_level0%d", level);
            sprintf(lockedButtonName, "btn_level0%d_lock", level);
        }
        else
        {
            sprintf(buttonName, "btn_level%d", level);
            sprintf(lockedButtonName, "btn_level%d_lock", level);
        }

        buttonNames.push_back(static_cast<std::string>(buttonName));
        lockedButtonNames.push_back(static_cast<std::string>(lockedButtonName));
    }

    m_eventInfo.m_unk_C = -1;
    InitButtons();
}

}

#include "game/CMinigameControls.h"
#include "functions.h"
#include "globals.h"
#include "game/FlashManager.h"
#include "game/VoxSoundManager.h"
#include "glitch/core/vector3d.h"

void CMinigameControls::setProgress(int value, int value2)
{
    m_unk_DC = value;
    m_unk_E0 = value2;
}

bool CMinigameControls::started()
{
    return m_unk_14;
}

int CMinigameControls::getUsefulWordsCount()
{
    return m_usefulWordsCount;
}

void CMinigameControls::stopCrane()
{
    FlashManager::GetInstance()->GotoFrame("btn_crane_up", "activated", 0);
    FlashManager::GetInstance()->GotoFrame("btn_crane_down", "activated", 0);
    FlashManager::GetInstance()->GotoFrame("btn_crane_left", "activated", 0);
    FlashManager::GetInstance()->GotoFrame("btn_crane_right", "activated", 0);
    moveCrane(0.0f, 0.0f);
}

void CMinigameControls::StopRailMoveSound()
{
    glitch::core::vector3d<float> a_vector3d;
    VoxSoundManager **voxSoundManager = static_cast<VoxSoundManager **>(&VoxSoundManager::Singleton);
    if (!VoxSoundManager::Singleton) {
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x3d, "../../src/IO/Audio/VoxSoundManager.h");
    }
    (*voxSoundManager)->Stop("sfx_crane_rail_move_start_loop", 0);
    a_vector3d.X = 0.0f;
    a_vector3d.Y = 0.0f;
    a_vector3d.Z = 0.0f;
    if (!*voxSoundManager) {
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x3d, "../../src/IO/Audio/VoxSoundManager.h");
    }
    (*voxSoundManager)->Play("sfx_crane_rail_move_end", a_vector3d, 0, 0);
}

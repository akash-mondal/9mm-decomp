#include "Menus/HudState.h"
#include "game/CGameObject.h"
#include "game/CLevel.h"
#include "game/FlashManager.h"
#include "game/VoxSoundManager.h"
#include "glitch/core/vector3d.h"
#include "functions.h"
#include "globals.h"

void Menus::HudState::SniperZoomIn()
{
    glitch::core::vector3d<float> a_vector3d;
    if (CLevel::GetLevel()) {
        CLevel *level = CLevel::GetLevel();
        if (level->GetPlayer()) {
            CGameObject *gameObject = CLevel::GetLevel()->GetPlayer();
            gameObject->SetVisible(0);
        }
    }
    float amount = m_unk_C4;
    CLevel::GetLevel()->m_gameCamera->SetFovInterpolation(amount, 190.0f);
    FlashManager::GetInstance()->SetButtonVisible(0x10, 0);
    FlashManager::GetInstance()->SetButtonVisible(0x11, 1);
    FlashManager::GetInstance()->SetButtonVisible(0xf, 0);
    CLevel::GetLevel()->m_unk_71 = 1;
    m_unk_770.SetVisible(1);
    VoxSoundManager **voxSoundManager = static_cast<VoxSoundManager **>(&VoxSoundManager::Singleton);
    if (!VoxSoundManager::Singleton) {
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x3d, "../../src/IO/Audio/VoxSoundManager.h");
    }
    VoxSoundManager *voxSoundManager2 = *voxSoundManager;
    if (!voxSoundManager2->IsPlaying("sfx_dsr1_zoom_in")) {
        a_vector3d.X = 0.0f;
        a_vector3d.Y = 0.0f;
        a_vector3d.Z = 0.0f;
        if (!*voxSoundManager) {
            printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x3d, "../../src/IO/Audio/VoxSoundManager.h");
        }
        (*voxSoundManager)->Play("sfx_dsr1_zoom_in", a_vector3d, 0, 0);
    }
}

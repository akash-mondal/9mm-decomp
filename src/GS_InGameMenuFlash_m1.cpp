#include "game/GS_InGameMenuFlash.h"
#include "game/FlashManager.h"
#include "game/MpManager.h"
#include "game/VoxSoundManager.h"
#include "glitch/core/vector3d.h"

extern "C" void ActivateStatusBar(int activate);

bool GS_InGameMenuFlash::Create()
{
    if (!MpManager::Singleton) {
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 110, "../../src/MultiplayerManager/MpManager.h");
    }
    if (MpManager::Singleton->IsMultiplayerGame()) {
        FlashManager::GetInstance()->PushMenu("MpInGameMenu", false);
        glitch::core::vector3df pos = { 0.0f, 0.0f, 0.0f };
        if (!VoxSoundManager::Singleton) {
            printf("assert %s failed(%d) %s\n", "0 != Singleton", 61, "../../src/IO/Audio/VoxSoundManager.h");
        }
        VoxSoundManager::Singleton->Play("sfx_pause", pos, 0, false);
    } else {
        FlashManager::GetInstance()->PushMenu("InGameMenuState", false);
        if (!VoxSoundManager::Singleton) {
            printf("assert %s failed(%d) %s\n", "0 != Singleton", 61, "../../src/IO/Audio/VoxSoundManager.h");
        }
        VoxSoundManager::Singleton->PauseAllSounds();
        glitch::core::vector3df pos = { 0.0f, 0.0f, 0.0f };
        if (!VoxSoundManager::Singleton) {
            printf("assert %s failed(%d) %s\n", "0 != Singleton", 61, "../../src/IO/Audio/VoxSoundManager.h");
        }
        VoxSoundManager::Singleton->Play("sfx_pause", pos, 0, false);
    }

    ActivateStatusBar(1);
    return true;
}

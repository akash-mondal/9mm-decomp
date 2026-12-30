#include "game/GS_InGameMenuFlash.h"
#include "game/FlashManager.h"
#include "game/MpManager.h"
#include "game/VoxSoundManager.h"
#include "glitch/core/vector3d.h"
#include "functions.h"
#include "globals.h"

extern "C" void ActivateStatusBar(int activate);

bool GS_InGameMenuFlash::isKindOf(int kind)
{
    return kind == 2;
}

void GS_InGameMenuFlash::Release()
{
    glitch::core::vector3df pos = { 0.0f, 0.0f, 0.0f };

    if (!VoxSoundManager::Singleton) {
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 61, "../../src/IO/Audio/VoxSoundManager.h");
    }
    VoxSoundManager::Singleton->Play("sfx_unpause", pos, 0, false);

    if (!MpManager::Singleton) {
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 110, "../../src/MultiplayerManager/MpManager.h");
    }
    if (!MpManager::Singleton->IsMultiplayerGame()) {
        if (!VoxSoundManager::Singleton) {
            printf("assert %s failed(%d) %s\n", "0 != Singleton", 61, "../../src/IO/Audio/VoxSoundManager.h");
        }
        VoxSoundManager::Singleton->ResumeAllSounds();
    }

    if (FlashManager::GetInstance()->GetDepth() > 0) {
        FlashManager::GetInstance()->PopMenu(false);
    }
    ActivateStatusBar(0);
}

void GS_InGameMenuFlash::Update()
{
    if (!MpManager::Singleton) {
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 110, "../../src/MultiplayerManager/MpManager.h");
    }

    if (MpManager::Singleton->IsMultiplayerGame()) {
        GetParent(0)->Update();
    }
}

GS_InGameMenuFlash::~GS_InGameMenuFlash()
{
}

void GS_InGameMenuFlash::Render()
{
    GetParent(0)->Render();
}

void GS_InGameMenuFlash::Resume()
{
}

void GS_InGameMenuFlash::Pause()
{
}

GS_InGameMenuFlash::GS_InGameMenuFlash()
{
}

#include "glitch/ps/PSConstants.h"
#include "game/GS_InGameMenuFlash.h"
#include "game/FlashManager.h"
#include "game/MpManager.h"
#include "game/VoxSoundManager.h"
#include "glitch/core/vector3d.h"

extern "C" void ActivateStatusBar(int activate);

bool GS_InGameMenuFlash::isKindOf(int kind)
{
    return kind == 2;
}

int GS_InGameMenuFlash::Create()
{
    if (MpManager::GetInstance()->IsMultiplayerGame())
    {
        FlashManager::GetInstance()->PushMenu("MpInGameMenu", false);
        VoxSoundManager::GetInstance()->Play("sfx_pause", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
    }
    else
    {
        FlashManager::GetInstance()->PushMenu("InGameMenuState", false);
        VoxSoundManager::GetInstance()->PauseAllSounds();
        VoxSoundManager::GetInstance()->Play("sfx_pause", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
    }
    ActivateStatusBar(1);
    return 1;
}

void GS_InGameMenuFlash::Release()
{
    VoxSoundManager::GetInstance()->Play("sfx_unpause", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
    if (!MpManager::GetInstance()->IsMultiplayerGame())
        VoxSoundManager::GetInstance()->ResumeAllSounds();
    if (FlashManager::GetInstance()->GetDepth() > 0)
        FlashManager::GetInstance()->PopMenu(false);
    ActivateStatusBar(0);
}

void GS_InGameMenuFlash::Update()
{
    if (MpManager::GetInstance()->IsMultiplayerGame())
        GetParent(0)->Update();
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

// place unknown
GS_InGameMenuFlash::GS_InGameMenuFlash()
{
}

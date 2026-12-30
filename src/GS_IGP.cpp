#include "game/GS_IGP.h"
#include "functions.h"
#include "globals.h"
#include "game/VoxSoundManager.h"
#include "game/Application.h"
#include "game/GS_MainMenuLoading.h"

bool GS_IGP::isKindOf(int value)
{
    return value == 0x17;
}

void GS_IGP::Render()
{
}

void GS_IGP::Resume()
{
}

void GS_IGP::Pause()
{
}

GS_IGP::GS_IGP()
{
    m_unk_10 = 0;
}

GS_IGP::~GS_IGP()
{
}

void GS_IGP::Release()
{
    VoxSoundManager **voxSoundManager = static_cast<VoxSoundManager **>(&VoxSoundManager::Singleton);
    if (!VoxSoundManager::Singleton) {
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x3d, "../../src/IO/Audio/VoxSoundManager.h");
    }
    (*voxSoundManager)->StopAllSounds(100);
}

void GS_IGP::Update()
{
    if (UpdateIGP()) {
        Application::GetInstance()->m_gxStateStack.ClearStateStack();
        GS_MainMenuLoading *gS_MainMenuLoading = new GS_MainMenuLoading(1);
        Application::GetInstance()->m_gxStateStack.PushState(gS_MainMenuLoading);
    }
}

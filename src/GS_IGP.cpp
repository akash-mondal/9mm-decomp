#include "glitch/ps/PSConstants.h"
#include "game/GS_IGP.h"
#include "game/VoxSoundManager.h"
#include "game/Application.h"
#include "game/GS_MainMenuLoading.h"

void OpenIGP();
bool UpdateIGP();

bool GS_IGP::isKindOf(int value)
{
    return value == 23;
}

int GS_IGP::Create()
{
    VoxSoundManager::GetInstance()->PauseAllSounds();
    VoxSoundManager::GetInstance()->Resume("sfx_menu_confirm");
    OpenIGP();
    return 1;
}

void GS_IGP::Release()
{
    VoxSoundManager::GetInstance()->StopAllSounds(100);
}

GS_IGP::~GS_IGP()
{
}

void GS_IGP::Update()
{
    if (UpdateIGP()) {
        Application::GetInstance()->m_gxStateStack.ClearStateStack();
        GS_MainMenuLoading *gS_MainMenuLoading = new GS_MainMenuLoading(1);
        Application::GetInstance()->m_gxStateStack.PushState(gS_MainMenuLoading);
    }
}

void GS_IGP::Resume()
{
}

void GS_IGP::Pause()
{
}

void GS_IGP::Render()
{
}

// place unknown
GS_IGP::GS_IGP()
{
    m_unk_10 = 0;
}

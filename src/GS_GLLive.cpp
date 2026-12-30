#include "glitch/ps/PSConstants.h"
#include "game/GS_GLLive.h"
#include "game/Application.h"
#include "game/CGameSettings.h"
#include "game/GS_MainMenuLoading.h"
#include "game/VoxSoundManager.h"
#include "game/COnline.h"
#include "game/GLXPlayerMessage.h"
#include "game/XPlayerManager.h"
#include <cstdio>
#include <cstring>

bool IsInGLLive();
void OpenGlLive();

bool GS_GLLive::isKindOf(int kind)
{
    return kind == 0x16;
}

GS_GLLive::GS_GLLive(bool enabled)
{
    m_unk_10 = 0;
    m_unk_11 = enabled;
}

void GLLSendInviteMessage()
{
    printf("GLLSendInviteMessage()\n");
    char game[64] = {0};
    char text[128] = {0};
    strcpy(game, "9mm");
    sprintf(text, "%s invites you to play %s", XPlayerManager::GetInstance()->pad_12, "9mm");
    char *friendName = Application::GetInstance()->m_unk_84;
    XPlayerManager::GetInstance()->m_online->m_unk_8->SendOnlineMessage(friendName, 8, game, text, -1, false);
}

GS_GLLive::~GS_GLLive()
{
}

int GS_GLLive::Create()
{
    VoxSoundManager::GetInstance()->StopAllSounds(100);
    OpenGlLive();
    return 1;
}

void GS_GLLive::Update()
{
    if (IsInGLLive()) {
        return;
    }

    Application::GetInstance()->m_gxStateStack.ClearStateStack();
    GS_MainMenuLoading *loading = new GS_MainMenuLoading(false);
    Application::GetInstance()->m_gxStateStack.PushState(loading);
}

void GLLGoOnline()
{
    printf("GLLGoOnline()\n");
    Application::GetInstance()->m_unk_7C = 2;
    CGameSettings::GetInstance()->m_unk_8 = 0;
    Application::GetInstance()->m_gxStateStack.ClearStateStack();
    GS_MainMenuLoading *loading = new GS_MainMenuLoading(false);
    Application::GetInstance()->m_gxStateStack.PushState(loading);
    Application::GetInstance()->m_gxStateStack.ResetTouch();
}

void GS_GLLive::Render()
{
}

void GS_GLLive::Release()
{
}

void GS_GLLive::Resume()
{
}

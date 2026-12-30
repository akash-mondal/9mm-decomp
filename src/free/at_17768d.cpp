#include "game/Application.h"
#include "game/CGameSettings.h"
#include "game/GS_MainMenuLoading.h"
#include "functions.h"
#include "globals.h"

void GLLGoOnline()
{
    puts("GLLGoOnline()");
    Application::GetInstance()->m_unk_7C = 2;
    CGameSettings *gameSettings = CGameSettings::GetInstance();
    gameSettings->m_unk_8 = 0;
    Application::GetInstance()->m_gxStateStack.ClearStateStack();
    GS_MainMenuLoading *object = new GS_MainMenuLoading(0);
    Application::GetInstance()->m_gxStateStack.PushState(object);
    Application::GetInstance()->m_gxStateStack.ResetTouch();
}

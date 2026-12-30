#include "game/GS_GLLive.h"
#include "game/Application.h"
#include "game/GS_MainMenuLoading.h"
#include "game/VoxSoundManager.h"

bool IsInGLLive();
void OpenGlLive();
extern char vt_005297a8[];

void GS_GLLive::Resume()
{
}

void GS_GLLive::Release()
{
}

void GS_GLLive::Render()
{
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

bool GS_GLLive::Create()
{
    if (!VoxSoundManager::Singleton) {
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 61,
            "../../src/IO/Audio/VoxSoundManager.h");
    }
    VoxSoundManager::Singleton->StopAllSounds(100);
    OpenGlLive();
    return true;
}

GS_GLLive::~GS_GLLive()
{
}

GS_GLLive::GS_GLLive(bool unk)
{
    reinterpret_cast<volatile void **>(this)[0] = vt_005297a8;
}

bool GS_GLLive::isKindOf(int kind)
{
    return kind == 0x16;
}

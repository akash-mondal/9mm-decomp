#include "game/LoadingFX.h"
#include "game/RenderFX.h"
#include "functions.h"
#include "globals.h"
#include "gameswf/player_context.h"

void LoadingFX::OnEvent(RenderFX::Event &event)
{
}

bool LoadingFX::CanHandleEvent(RenderFX::Event &event)
{
    return 1;
}

void LoadingFX::OnFSCommand(const char *text, const char *text2)
{
}

int LoadingFX::Load(const char *text, gameswf::player_context *a_player_context)
{
    gameswf::player_context *a_player_context2 = RenderFX::CreateContext(m_initializationParameters);
    m_player_context = a_player_context2;
    return RenderFX::Load(text, a_player_context2);
}

void LoadingFX::Unload()
{
    RenderFX::Unload();
    if (m_player_context) {
        RenderFX::DestroyContext(m_player_context);
        m_player_context = 0;
    }
}

LoadingFX::~LoadingFX()
{
    LoadingFX::Unload();
}

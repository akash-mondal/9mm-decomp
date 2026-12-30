// Game/CGLLive_e2.cpp
#include "game/CGLLive.h"

void CGLLive::StartLobbyConnect()
{
    m_unk_128 = static_cast<LiveState>(1);
    m_unk_124 = static_cast<LiveState>(2);
    m_unk_12C = 0;
    IsHandleEventGetLobbyServer();
}

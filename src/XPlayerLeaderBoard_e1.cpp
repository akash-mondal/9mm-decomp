#include "game/XPlayerLeaderBoard.h"
#include "functions.h"
#include "globals.h"
#include "glitch/video/ITexture.h"

int XPlayerLeaderBoard::getLeaderboardState()
{
    return m_leaderboardState;
}

bool XPlayerLeaderBoard::OnUpdateFailure(int value)
{
    GetNextResponseIntToken();
    m_leaderboardState = 10;
    return 1;
}

boost::intrusive_ptr<glitch::video::ITexture> XPlayerLeaderBoard::getCurrentPlayerLeaderboardAvatar()
{
    glitch::video::ITexture *texture = m_unk_CC.get();
    return texture;
}

int XPlayerLeaderBoard::getLeaderboardSize()
{
    if (m_unk_44) {
        return m_unk_40;
    }
    return -1;
}

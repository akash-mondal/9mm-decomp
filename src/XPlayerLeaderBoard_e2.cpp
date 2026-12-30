#include "game/XPlayerLeaderBoard.h"
#include "glitch/video/ITexture.h"

namespace glitch {
namespace video {

class CTextureManager
{
public:
    void removeTexture(boost::intrusive_ptr<ITexture>& texture);
};

}
}

struct TextureManagerOwner
{
    char m_unknown[0xb8];
    glitch::video::CTextureManager *m_textureManager;
};

struct DeviceView
{
    char m_unknown[0x10];
    TextureManagerOwner *m_textureManagerOwner;
};

extern "C" DeviceView *g_device;

void XPlayerLeaderBoard::setCurrentPlayerLeaderboardAvatar(boost::intrusive_ptr<glitch::video::ITexture> avatar)
{
    if (m_unk_CC.get())
        g_device->m_textureManagerOwner->m_textureManager->removeTexture(m_unk_CC);
    m_unk_CC.reset();
    m_unk_CC = avatar;
}

bool XPlayerLeaderBoard::OnUpdateSuccess(int response)
{
    switch (response)
    {
    case 0x259:
        if (m_leaderboardState == 0)
        {
            m_leaderboardState = 1;
            m_unk_54[5] = m_unk_D0[0];
            if (m_unk_54[6] == -0xa2c2a)
                m_unk_54[6] = 0;
            m_unk_54[6] += m_unk_D0[1];
            if (m_unk_54[7] == -0xa2c2a)
                m_unk_54[7] = 0;
            m_unk_54[7] += m_unk_D0[2];
            if (m_unk_54[8] == -0xa2c2a)
                m_unk_54[8] = 0;
            m_unk_54[8] += m_unk_D0[3];
            if (m_unk_54[9] == -0xa2c2a)
                m_unk_54[9] = 0;
            m_unk_54[9] += m_unk_D0[4];
            if (m_unk_54[10] == -0xa2c2a)
                m_unk_54[10] = 0;
            m_unk_54[10] += m_unk_D0[5];
            m_unk_54[11] = m_unk_D0[6];
        }
        if (m_leaderboardState == 2)
            m_leaderboardState = 3;
        break;
    case 0x265:
        m_leaderboardState = 9;
        clearLeaderboard();
        processRankingAround(m_unk_24);
        break;
    case 0x264:
        if (m_leaderboardState == 6)
        {
            m_leaderboardState = 7;
            clearLeaderboard();
            processRanking(m_unk_24);
        }
        if (m_leaderboardState == 4)
        {
            m_leaderboardState = 5;
            processMyRanking(m_unk_24);
        }
        break;
    }
    return true;
}

void XPlayerLeaderBoard::DeleteAvatars()
{
    for (int i = 0; i < m_unk_40; ++i)
    {
        if (m_unk_60[i])
            g_device->m_textureManagerOwner->m_textureManager->removeTexture(m_unk_60[i]);
    }
}

void XPlayerLeaderBoard::Update()
{
    GLXPlayerWebComponent::Update();
}

XPlayerLeaderBoard::~XPlayerLeaderBoard()
{
    if (m_unk_CC.get())
        g_device->m_textureManagerOwner->m_textureManager->removeTexture(m_unk_CC);
    m_unk_CC.reset();
    clearLeaderboard();
}

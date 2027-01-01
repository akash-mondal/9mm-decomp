#include "glitch/ps/PSConstants.h"

// XPlayerLeaderBoard.cpp
// Ranking lists of the online service: requests, answers and the player's own results.
#include "game/XPlayerLeaderBoard.h"

#include "game/GLXPlayerHttp.h"
#include "glitch/IDevice.h"
#include "glitch/video/CNullDriver.h"
#include "glitch/video/CTextureManager.h"
#include "glitch/video/ITexture.h"
#include <cstdio>
#include <cstring>
extern "C" {
void getValue(char *text, char *value, int index, char separator);
int XP_API_STRCMP(const char *, const char *);
int XP_API_ATOI(const char *);
int XP_API_STRLEN(const char *);
void XP_API_STRCPY(char *, const char *);
void XP_API_MEMSET(void *, int, unsigned int);
}
extern glitch::IDevice *g_device;
static const char BASE64_STRING[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/";

enum
{
    NO_VALUE = -666666
};

XPlayerLeaderBoard::~XPlayerLeaderBoard()
{
    if (m_unk_CC.get())
        g_device->m_nullDriver->m_textureManager->removeTexture(m_unk_CC);
    m_unk_CC.reset();
    clearLeaderboard();
}

void XPlayerLeaderBoard::setCurrentPlayerLeaderboardAvatar(boost::intrusive_ptr<glitch::video::ITexture> avatar)
{
    if (m_unk_CC.get())
        g_device->m_nullDriver->m_textureManager->removeTexture(m_unk_CC);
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
            m_unk_68 = m_unk_D0[0];
            if (m_unk_6C == NO_VALUE)
                m_unk_6C = 0;
            m_unk_6C += m_unk_D0[1];
            if (m_unk_70 == NO_VALUE)
                m_unk_70 = 0;
            m_unk_70 += m_unk_D0[2];
            if (m_unk_74 == NO_VALUE)
                m_unk_74 = 0;
            m_unk_74 += m_unk_D0[3];
            if (m_unk_78 == NO_VALUE)
                m_unk_78 = 0;
            m_unk_78 += m_unk_D0[4];
            if (m_unk_7C == NO_VALUE)
                m_unk_7C = 0;
            m_unk_7C += m_unk_D0[5];
            m_unk_80 = m_unk_D0[6];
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

void XPlayerLeaderBoard::processRanking(char *response)
{
    char token[64];
    int field;
    int fields = 0;
    getValue(response, token, 0, '|');
    if (XP_API_STRCMP(token, "y") == 0) {
        getValue(response, token, 1, '|');
        if (XP_API_STRCMP(token, "n") == 0) {
            fields = -1;
            field = 2;
        } else {
            m_unk_64 = XP_API_ATOI(token);
            if (m_unk_64 < 0) {
                m_unk_64 = NO_VALUE;
                m_unk_68 = NO_VALUE;
                m_unk_6C = NO_VALUE;
                m_unk_70 = NO_VALUE;
                m_unk_74 = NO_VALUE;
                m_unk_C8 = NULL;
            } else {
                getValue(response, token, 3, '|');
                m_unk_C8 = new char[XP_API_STRLEN(token) + 1];
                XP_API_STRCPY(m_unk_C8, token);
                getValue(response, token, 4, '|');
                m_unk_68 = XP_API_ATOI(token);
                getValue(response, token, 5, '|');
                m_unk_6C = XP_API_ATOI(token);
                getValue(response, token, 6, '|');
                m_unk_70 = XP_API_ATOI(token);
                getValue(response, token, 7, '|');
                m_unk_74 = XP_API_ATOI(token);
            }
            field = 8;
            fields = 0;
        }
    } else if (XP_API_STRCMP(token, "n") == 0) {
        field = 1;
        fields = 0;
    } else {
        return;
    }

    for (int index = 0; index < XP_API_STRLEN(response); ++index)
        if (response[index] == '|')
            fields++;
    if (m_unk_64 >= 0)
        fields -= 7;
    m_unk_40 = fields / 7;
    if (m_unk_40 <= 0)
        return;

    m_unk_44 = new char *[m_unk_40];
    for (int index = 0; index < m_unk_40; ++index)
        m_unk_44[index] = 0;
    m_unk_48 = new char *[m_unk_40];
    for (int index = 0; index < m_unk_40; ++index)
        m_unk_48[index] = 0;
    m_unk_4C = new int[m_unk_40];
    m_unk_5C = new int[m_unk_40];
    m_unk_50 = new int[m_unk_40];
    m_unk_54 = new int[m_unk_40];
    m_unk_58 = new int[m_unk_40];
    m_unk_60 = new boost::intrusive_ptr<glitch::video::ITexture>[m_unk_40];
    for (int index = 0; index < m_unk_40; ++index)
        m_unk_60[index].reset();
    for (int index = 0; index < m_unk_40; ++index) {
        getValue(response, token, field++, '|');
        m_unk_4C[index] = XP_API_ATOI(token);
        getValue(response, token, field++, '|');
        m_unk_44[index] = new char[XP_API_STRLEN(token) + 1];
        XP_API_STRCPY(m_unk_44[index], token);
        getValue(response, token, field++, '|');
        m_unk_48[index] = new char[XP_API_STRLEN(token) + 1];
        XP_API_STRCPY(m_unk_48[index], token);
        getValue(response, token, field++, '|');
        m_unk_5C[index] = XP_API_ATOI(token);
        getValue(response, token, field++, '|');
        m_unk_50[index] = XP_API_ATOI(token);
        getValue(response, token, field++, '|');
        m_unk_54[index] = XP_API_ATOI(token);
        getValue(response, token, field++, '|');
        m_unk_58[index] = XP_API_ATOI(token);
    }
}

void XPlayerLeaderBoard::processRankingAround(char *response)
{
    int fields = 1;
    for (int index = 0; index < XP_API_STRLEN(response); ++index)
        if (response[index] == '|')
            fields++;
    int count = fields / 7;
    m_unk_40 = count;
    if (count > 0) {
        m_unk_44 = new char *[m_unk_40];
        for (int index = 0; index < m_unk_40; ++index)
            m_unk_44[index] = 0;
        m_unk_48 = new char *[m_unk_40];
        for (int index = 0; index < m_unk_40; ++index)
            m_unk_48[index] = 0;
        m_unk_4C = new int[m_unk_40];
        m_unk_5C = new int[m_unk_40];
        m_unk_50 = new int[m_unk_40];
        m_unk_54 = new int[m_unk_40];
        m_unk_58 = new int[m_unk_40];
        m_unk_60 = new boost::intrusive_ptr<glitch::video::ITexture>[m_unk_40];
        for (int index = 0; index < m_unk_40; ++index)
            m_unk_60[index].reset();
        char token[64];
        int field = 0;
        for (int index = 0; index < m_unk_40; ++index) {
            getValue(response, token, field++, '|');
            m_unk_4C[index] = XP_API_ATOI(token);
            getValue(response, token, field++, '|');
            m_unk_44[index] = new char[XP_API_STRLEN(token) + 1];
            XP_API_STRCPY(m_unk_44[index], token);
            getValue(response, token, field++, '|');
            m_unk_48[index] = new char[XP_API_STRLEN(token) + 1];
            XP_API_STRCPY(m_unk_48[index], token);
            getValue(response, token, field++, '|');
            m_unk_5C[index] = XP_API_ATOI(token);
            getValue(response, token, field++, '|');
            m_unk_50[index] = XP_API_ATOI(token);
            getValue(response, token, field++, '|');
            m_unk_54[index] = XP_API_ATOI(token);
            getValue(response, token, field++, '|');
            m_unk_58[index] = XP_API_ATOI(token);
        }
    }
}

XPlayerLeaderBoard::XPlayerLeaderBoard() : GLXPlayerWebComponent()
{
    GLXPlayerWebComponent::LoadConfig();
    m_glxPlayerHttp = new GLXPlayerHttp(m_unk_10, m_unk_18, m_unk_14);
    m_unk_44 = 0;
    m_unk_48 = 0;
    m_unk_4C = 0;
    m_unk_50 = 0;
    m_unk_54 = 0;
    m_unk_58 = 0;
    m_unk_5C = 0;
    m_unk_40 = NO_VALUE;
    m_unk_64 = NO_VALUE;
    m_unk_68 = NO_VALUE;
    m_unk_6C = NO_VALUE;
    m_unk_70 = NO_VALUE;
    m_unk_74 = NO_VALUE;
    m_unk_78 = NO_VALUE;
    m_unk_7C = NO_VALUE;
    m_unk_80 = NO_VALUE;
    m_unk_84 = NO_VALUE;
    m_unk_88 = NO_VALUE;
    for (int i = 0; i < 3; i++) {
        m_unk_8C[i] = NO_VALUE;
        m_unk_BC[i] = NO_VALUE;
    }
    for (int i = 0; i < 9; i++)
        m_unk_98[i] = NO_VALUE;
    m_unk_C8 = 0;
    m_unk_CC.reset();
    m_unk_60 = 0;
}

void XPlayerLeaderBoard::clearLeaderboard()
{
    if (m_unk_44) {
        for (int index = 0; index < m_unk_40; ++index) {
            if (m_unk_44[index]) {
                delete[] m_unk_44[index];
                m_unk_44[index] = 0;
            }
        }
        delete[] m_unk_44;
        m_unk_44 = 0;
    }
    m_unk_44 = 0;
    if (m_unk_48) {
        for (int index = 0; index < m_unk_40; ++index) {
            if (m_unk_48[index]) {
                delete[] m_unk_48[index];
                m_unk_48[index] = 0;
            }
        }
        delete[] m_unk_48;
        m_unk_48 = 0;
    }
    m_unk_48 = 0;
    if (m_unk_4C) {
        delete m_unk_4C;
        m_unk_4C = 0;
    }
    m_unk_4C = 0;
    if (m_unk_50) {
        delete m_unk_50;
        m_unk_50 = 0;
    }
    m_unk_50 = 0;
    if (m_unk_54) {
        delete m_unk_54;
        m_unk_54 = 0;
    }
    m_unk_54 = 0;
    if (m_unk_58) {
        delete m_unk_58;
        m_unk_58 = 0;
    }
    m_unk_58 = 0;
    if (m_unk_5C) {
        delete m_unk_5C;
        m_unk_5C = 0;
    }
    m_unk_5C = 0;
    if (m_unk_C8) {
        delete m_unk_C8;
        m_unk_C8 = 0;
    }
    DeleteAvatars();
    if (m_unk_60) {
        delete[] m_unk_60;
        m_unk_60 = 0;
    }
    m_unk_40 = NO_VALUE;
}

void XPlayerLeaderBoard::DeleteAvatars()
{
    for (int i = 0; i < m_unk_40; ++i)
    {
        if (m_unk_60[i])
            g_device->m_nullDriver->m_textureManager->removeTexture(m_unk_60[i]);
    }
}

void XPlayerLeaderBoard::Update()
{
    GLXPlayerWebComponent::Update();
}

bool XPlayerLeaderBoard::OnUpdateFailure(int value)
{
    GetNextResponseIntToken();
    m_leaderboardState = 10;
    return 1;
}

bool XPlayerLeaderBoard::UploadScore(
    int xp, int matches, int kills, int deaths, int wins, int headshots, int maxDistance, char *version)
{
    m_leaderboardState = 0;
    m_unk_D0[0] = xp;
    m_unk_D0[1] = matches;
    m_unk_D0[2] = kills;
    m_unk_D0[3] = deaths;
    m_unk_D0[4] = wins;
    m_unk_D0[5] = headshots;
    m_unk_D0[6] = maxDistance;
    char request[4096];
    XP_API_MEMSET(request, 0, sizeof(request));
    if (version)
        sprintf(request, "g|%d|i|%d|u|%s|xp|%d|mp|%d|kill|%d|death|%d|win|%d|hd|%d|md|%d|v|%s|", 101, m_ggi, m_uid, xp, matches, kills, deaths, wins, headshots, maxDistance, version);
    else
        sprintf(request, "g|%d|i|%d|u|%s|xp|%d|mp|%d|kill|%d|death|%d|win|%d|hd|%d|md|%d|", 101, m_ggi, m_uid, xp, matches, kills, deaths, wins, headshots, maxDistance);
    return SendByGet(request);
}

bool XPlayerLeaderBoard::UploadProgress(
    int cash, int rewards, int armor1, int armor2, int armor3, int ammo1, int ammo2, int ammo3, int ammo4, int ammo5, int ammo6, int ammo7, int ammo8, int ammo9, int unlock1, int unlock2, int unlock3, char *version)
{
    m_leaderboardState = 2;
    char request[4096];
    XP_API_MEMSET(request, 0, sizeof(request));
    if (version)
        sprintf(request, "g|%d|i|%d|u|%s|cash|%d|rwd|%d|ar1|%d|ar2|%d|ar3|%d|am1|%d|am2|%d|am3|%d|am4|%d|am5|%d|am6|%d|am7|%d|am8|%d|am9|%d|un1|%d|un2|%d|un3|%d|v|%s|", 101, m_ggi, m_uid, cash, rewards, armor1, armor2, armor3, ammo1, ammo2, ammo3, ammo4, ammo5, ammo6, ammo7, ammo8, ammo9, unlock1, unlock2, unlock3, version);
    else
        sprintf(request, "g|%d|i|%d|u|%s|cash|%d|rwd|%d|ar1|%d|ar2|%d|ar3|%d|am1|%d|am2|%d|am3|%d|am4|%d|am5|%d|am6|%d|am7|%d|am8|%d|am9|%d|un1|%d|un2|%d|un3|%d|", 101, m_ggi, m_uid, cash, rewards, armor1, armor2, armor3, ammo1, ammo2, ammo3, ammo4, ammo5, ammo6, ammo7, ammo8, ammo9, unlock1, unlock2, unlock3);
    return SendByGet(request);
}

bool XPlayerLeaderBoard::UploadAll(
    int xp, int matches, int kills, int deaths, int wins, int headshots, int maxDistance, int cash, int rewards, int armor1, int armor2, int armor3, int ammo1, int ammo2, int ammo3, int ammo4, int ammo5, int ammo6, int ammo7, int ammo8, int ammo9, int unlock1, int unlock2, int unlock3, char *version)
{
    m_leaderboardState = 0;
    m_unk_D0[0] = xp;
    m_unk_D0[1] = matches;
    m_unk_D0[2] = kills;
    m_unk_D0[3] = deaths;
    m_unk_D0[4] = wins;
    m_unk_D0[5] = headshots;
    m_unk_D0[6] = maxDistance;
    char request[4096];
    XP_API_MEMSET(request, 0, sizeof(request));
    if (version)
        sprintf(request, "g|%d|i|%d|u|%s|xp|%d|mp|%d|kill|%d|death|%d|win|%d|hd|%d|md|%d|cash|%d|rwd|%d|ar1|%d|ar2|%d|ar3|%d|am1|%d|am2|%d|am3|%d|am4|%d|am5|%d|am6|%d|am7|%d|am8|%d|am9|%d|un1|%d|un2|%d|un3|%d|v|%s|", 101, m_ggi, m_uid, xp, matches, kills, deaths, wins, headshots, maxDistance, cash, rewards, armor1, armor2, armor3, ammo1, ammo2, ammo3, ammo4, ammo5, ammo6, ammo7, ammo8, ammo9, unlock1, unlock2, unlock3, version);
    else
        sprintf(request, "g|%d|i|%d|u|%s|xp|%d|mp|%d|kill|%d|death|%d|win|%d|hd|%d|md|%d|cash|%d|rwd|%d|ar1|%d|ar2|%d|ar3|%d|am1|%d|am2|%d|am3|%d|am4|%d|am5|%d|am6|%d|am7|%d|am8|%d|am9|%d|un1|%d|un2|%d|un3|%d|", 101, m_ggi, m_uid, xp, matches, kills, deaths, wins, headshots, maxDistance, cash, rewards, armor1, armor2, armor3, ammo1, ammo2, ammo3, ammo4, ammo5, ammo6, ammo7, ammo8, ammo9, unlock1, unlock2, unlock3);
    return SendByGet(request);
}

bool XPlayerLeaderBoard::SendGetRankingTop(int page, int count, int orderBy)
{
    m_leaderboardState = page == 0 ? 4 : 6;
    char request[4096];
    XP_API_MEMSET(request, 0, sizeof(request));
    XP_API_MEMSET(request, 0, sizeof(request));
    sprintf(request, "g|%d|i|%d|u|%s|p|%d|x|%d|ob|%d|", 112, m_ggi, m_uid, page, count, orderBy);
    return SendByPost(request);
}

bool XPlayerLeaderBoard::SendGetRankingAround(int page, int orderBy)
{
    m_leaderboardState = 8;
    char request[4096];
    XP_API_MEMSET(request, 0, sizeof(request));
    XP_API_MEMSET(request, 0, sizeof(request));
    sprintf(request, "g|%d|i|%d|u|%s|p|%d|ob|%d|", 113, m_ggi, m_uid, page, orderBy);
    return SendByPost(request);
}

void XPlayerLeaderBoard::processMyRanking(char *response)
{
    char token[64];
    getValue(response, token, 0, '|');
    if (XP_API_STRCMP(token, "y") == 0) {
        getValue(response, token, 1, '|');
        if (XP_API_STRCMP(token, "n") != 0) {
            m_unk_64 = XP_API_ATOI(token);
            if (m_unk_64 < 0) {
                m_unk_C8 = NULL;
                m_unk_64 = NO_VALUE;
                m_unk_68 = NO_VALUE;
                m_unk_6C = NO_VALUE;
                m_unk_70 = NO_VALUE;
                m_unk_74 = NO_VALUE;
                m_unk_78 = NO_VALUE;
                m_unk_7C = NO_VALUE;
                m_unk_80 = NO_VALUE;
                m_unk_84 = NO_VALUE;
                m_unk_88 = NO_VALUE;
                for (int i = 0; i < 3; i++) {
                    m_unk_8C[i] = NO_VALUE;
                    m_unk_BC[i] = NO_VALUE;
                }
                for (int i = 0; i < 9; i++)
                    m_unk_98[i] = NO_VALUE;
            } else {
                int field = 3;
                getValue(response, token, field++, '|');
                m_unk_C8 = new char[XP_API_STRLEN(token) + 1];
                XP_API_STRCPY(m_unk_C8, token);
                getValue(response, token, field++, '|');
                m_unk_68 = XP_API_ATOI(token);
                getValue(response, token, field++, '|');
                m_unk_6C = XP_API_ATOI(token);
                getValue(response, token, field++, '|');
                m_unk_70 = XP_API_ATOI(token);
                getValue(response, token, field++, '|');
                m_unk_74 = XP_API_ATOI(token);
                getValue(response, token, field++, '|');
                m_unk_78 = XP_API_ATOI(token);
                getValue(response, token, field++, '|');
                m_unk_7C = XP_API_ATOI(token);
                getValue(response, token, field++, '|');
                m_unk_80 = XP_API_ATOI(token);
                getValue(response, token, field++, '|');
                m_unk_84 = XP_API_ATOI(token);
                getValue(response, token, field++, '|');
                m_unk_88 = XP_API_ATOI(token);
                for (int i = 0; i < 3; i++) {
                    getValue(response, token, field++, '|');
                    m_unk_8C[i] = XP_API_ATOI(token);
                }
                for (int i = 0; i < 9; i++) {
                    getValue(response, token, field++, '|');
                    m_unk_98[i] = XP_API_ATOI(token);
                }
                for (int i = 0; i < 3; i++) {
                    getValue(response, token, field++, '|');
                    m_unk_BC[i] = XP_API_ATOI(token);
                }
            }
        }
    } else if (XP_API_STRCMP(token, "n") == 0) {
        return;
    }
}

void XPlayerLeaderBoard::Base64_decode(const char *text, int length, char *&data, int &dataLength)
{
    if (!text) {
        data = NULL;
        dataLength = -1;
        return;
    }
    if (length == 0) {
        data = new char[1];
        data[0] = 0;
        dataLength = 0;
        return;
    }
    if (data)
        delete data;

    unsigned char values[256] = {0};
    values[0] = 0xff;
    for (int i = 0; i < 64; i++)
        values[BASE64_STRING[i]] = i;

    int count;
    int padding = 0;
    for (int i = 1; i <= 2; i++)
        if (text[length - i] == '=')
            padding++;
    count = length - padding;
    char *sextets = new char[count];
    memcpy(sextets, text, count);
    for (int i = 0; i < count; i++)
        sextets[i] = values[text[i]];

    dataLength = length * 3 / 4 - padding;
    data = new char[dataLength];
    for (int out = 0, in = 0; out < dataLength - 2 && in < count - 3; out += 3, in += 4) {
        data[out] = ((sextets[in] & 0x3f) << 2) | ((sextets[in + 1] >> 4) & 3);
        data[out + 1] = ((sextets[in + 1] & 0x3f) << 4) | ((sextets[in + 2] >> 2) & 0xf);
        data[out + 2] = ((sextets[in + 2] & 0x3f) << 6) | (sextets[in + 3] & 0x3f);
    }
    if (padding > 0) if (padding <= 2) {
        int rest = 3 - padding;
        data[dataLength - rest] = ((sextets[count - (4 - padding)] & 0x3f) << 2) | ((sextets[count - rest] >> 4) & 3);
        if (padding == 1)
            data[dataLength - 1] = ((sextets[count - 2] & 0x3f) << 4) | ((sextets[count - 1] >> 2) & 0xf);
    }
    delete sextets;
}

boost::intrusive_ptr<glitch::video::ITexture> XPlayerLeaderBoard::getCurrentPlayerLeaderboardAvatar()
{
    glitch::video::ITexture *texture = m_unk_CC.get();
    return texture;
}

int XPlayerLeaderBoard::getLeaderboardEntryPlayerPosition(int index)
{
    if (index < m_unk_40 && m_unk_4C)
        return m_unk_4C[index];
    return -1;
}

bool XPlayerLeaderBoard::getLeaderboardEntry(int index, char *&name, int &position, int &xp, int &matches, int &kills, int &deaths)
{
    if (index < m_unk_40 && m_unk_44) {
        name = m_unk_44[index];
        position = m_unk_4C[index];
        xp = m_unk_5C[index];
        matches = m_unk_50[index];
        kills = m_unk_54[index];
        deaths = m_unk_58[index];
        return true;
    }
    return false;
}

int XPlayerLeaderBoard::getLeaderboardSize()
{
    if (m_unk_44) {
        return m_unk_40;
    }
    return -1;
}

int XPlayerLeaderBoard::getLeaderboardState()
{
    return m_leaderboardState;
}

int XPlayerLeaderBoard::getCurrentPlayerLeaderboardDeaths()
{
    return m_unk_74 == NO_VALUE ? 0 : m_unk_74;
}

int XPlayerLeaderBoard::getCurrentPlayerLeaderboardKills()
{
    return m_unk_70 == NO_VALUE ? 0 : m_unk_70;
}

int XPlayerLeaderBoard::getCurrentPlayerLeaderboardXP()
{
    return m_unk_68 == NO_VALUE ? 0 : m_unk_68;
}

int XPlayerLeaderBoard::getCurrentPlayerLeaderboardMatches()
{
    return m_unk_6C == NO_VALUE ? 0 : m_unk_6C;
}

int XPlayerLeaderBoard::getCurrentPlayerLeaderboardHeadshots()
{
    return m_unk_7C == NO_VALUE ? 0 : m_unk_7C;
}

void XPlayerLeaderBoard::getCurrentPlayerLeaderboardProgress(
    int &wins, int &headshots, int &maxDistance, int &cash, int &rewards, int &armor1, int &armor2, int &armor3, int &ammo1, int &ammo2, int &ammo3, int &ammo4, int &ammo5, int &ammo6, int &ammo7, int &ammo8, int &ammo9, int &unlock1, int &unlock2, int &unlock3)
{
    if (m_unk_78 == NO_VALUE) {
        wins = 0;
        headshots = 0;
        maxDistance = 0;
        cash = 0;
        rewards = 0;
        armor1 = 0;
        armor2 = 0;
        armor3 = 0;
        ammo1 = 0;
        ammo2 = 0;
        ammo3 = 0;
        ammo4 = 0;
        ammo5 = 0;
        ammo6 = 0;
        ammo7 = 0;
        ammo8 = 0;
        ammo9 = 0;
        unlock1 = 0;
        unlock2 = 0;
        unlock3 = 0;
    } else {
        wins = m_unk_78;
        headshots = m_unk_7C;
        maxDistance = m_unk_80;
        cash = m_unk_84;
        rewards = m_unk_88;
        armor1 = m_unk_8C[0];
        armor2 = m_unk_8C[1];
        armor3 = m_unk_8C[2];
        ammo1 = m_unk_98[0];
        ammo2 = m_unk_98[1];
        ammo3 = m_unk_98[2];
        ammo4 = m_unk_98[3];
        ammo5 = m_unk_98[4];
        ammo6 = m_unk_98[5];
        ammo7 = m_unk_98[6];
        ammo8 = m_unk_98[7];
        ammo9 = m_unk_98[8];
        unlock1 = m_unk_BC[0];
        unlock2 = m_unk_BC[1];
        unlock3 = m_unk_BC[2];
    }
}

int XPlayerLeaderBoard::getCurrentPlayerLeaderboardPosition()
{
    return m_unk_64 == NO_VALUE ? 0 : m_unk_64;
}

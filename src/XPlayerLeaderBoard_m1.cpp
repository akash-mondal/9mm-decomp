#include "game/XPlayerLeaderBoard.h"

extern "C" {
void getValue(char *, char *, int, char);
int XP_API_STRCMP(const char *, const char *);
int XP_API_ATOI(const char *);
int XP_API_STRLEN(const char *);
void XP_API_STRCPY(char *, const char *);
void XP_API_MEMSET(void *, int, unsigned int);
}

int XPlayerLeaderBoard::processMyRanking(char *response)
{
    int ranking;
    int index;
    char *name;
    int field15;
    int field17;
    int field26;
    char token[64];
    getValue(response, token, 0, '|');
    if (XP_API_STRCMP(token, "y") == 0) {
        getValue(response, token, 1, '|');
        if (XP_API_STRCMP(token, "n") != 0) {
            ranking = XP_API_ATOI(token);
            m_unk_54[4] = ranking;
            if (ranking < 0) {
                m_unk_C8 = 0;
                m_unk_54[4] = -666666;
                m_unk_54[5] = -666666;
                m_unk_54[6] = -666666;
                m_unk_54[7] = -666666;
                m_unk_54[8] = -666666;
                m_unk_54[9] = -666666;
                m_unk_54[10] = -666666;
                m_unk_54[11] = -666666;
                m_unk_54[12] = -666666;
                m_unk_54[13] = -666666;
                m_unk_54[14] = -666666;
                m_unk_98[9] = -666666;
                m_unk_54[15] = -666666;
                m_unk_98[10] = -666666;
                m_unk_54[16] = -666666;
                m_unk_98[11] = -666666;
                index = 0;
                while (index != 9) {
                    m_unk_98[index] = -666666;
                    index += 1;
                }
            } else {
                getValue(response, token, 3, '|');
                name = new char[XP_API_STRLEN(token) + 1];
                m_unk_C8 = name;
                XP_API_STRCPY(m_unk_C8, token);
                getValue(response, token, 4, '|');
                m_unk_54[5] = XP_API_ATOI(token);
                getValue(response, token, 5, '|');
                m_unk_54[6] = XP_API_ATOI(token);
                getValue(response, token, 6, '|');
                m_unk_54[7] = XP_API_ATOI(token);
                getValue(response, token, 7, '|');
                m_unk_54[8] = XP_API_ATOI(token);
                getValue(response, token, 8, '|');
                m_unk_54[9] = XP_API_ATOI(token);
                getValue(response, token, 9, '|');
                m_unk_54[10] = XP_API_ATOI(token);
                getValue(response, token, 10, '|');
                m_unk_54[11] = XP_API_ATOI(token);
                getValue(response, token, 11, '|');
                m_unk_54[12] = XP_API_ATOI(token);
                getValue(response, token, 12, '|');
                m_unk_54[13] = XP_API_ATOI(token);
                getValue(response, token, 13, '|');
                m_unk_54[14] = XP_API_ATOI(token);
                field15 = 14;
                while (field15 != 16) {
                    getValue(response, token, field15, '|');
                    m_unk_54[field15 + 1] = XP_API_ATOI(token);
                    field15 += 1;
                }
                getValue(response, token, 16, '|');
                m_unk_98[0] = XP_API_ATOI(token);
                field17 = 17;
                while (field17 != 25) {
                    getValue(response, token, field17, '|');
                    m_unk_98[field17 - 16] = XP_API_ATOI(token);
                    field17 += 1;
                }
                getValue(response, token, 25, '|');
                m_unk_98[9] = XP_API_ATOI(token);
                field26 = 26;
                while (field26 != 28) {
                    getValue(response, token, field26, '|');
                    m_unk_98[field26 - 16] = XP_API_ATOI(token);
                    field26 += 1;
                }
            }
        }
    } else {
        XP_API_STRCMP(token, "n");
    }
    return 0;
}

void XPlayerLeaderBoard::getCurrentPlayerLeaderboardProgress(
    int &wins, int &headshots, int &maxDistance, int &cash, int &rewards, int &armor1, int &armor2, int &armor3, int &ammo1, int &ammo2, int &ammo3, int &ammo4, int &ammo5, int &ammo6, int &ammo7, int &ammo8, int &ammo9, int &unlock1, int &unlock2, int &unlock3)
{
    if (m_unk_54[9] == -666666) {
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
        wins = m_unk_54[9];
        headshots = m_unk_54[10];
        maxDistance = m_unk_54[11];
        cash = m_unk_54[12];
        rewards = m_unk_54[13];
        armor1 = m_unk_54[14];
        armor2 = m_unk_54[15];
        armor3 = m_unk_54[16];
        ammo1 = m_unk_98[0];
        ammo2 = m_unk_98[1];
        ammo3 = m_unk_98[2];
        ammo4 = m_unk_98[3];
        ammo5 = m_unk_98[4];
        ammo6 = m_unk_98[5];
        ammo7 = m_unk_98[6];
        ammo8 = m_unk_98[7];
        ammo9 = m_unk_98[8];
        unlock1 = m_unk_98[9];
        unlock2 = m_unk_98[10];
        unlock3 = m_unk_98[11];
    }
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
        sprintf(request, "g|%d|i|%d|u|%s|xp|%d|mp|%d|kill|%d|death|%d|win|%d|hd|%d|md|%d|cash|%d|rwd|%d|ar1|%d|ar2|%d|ar3|%d|am1|%d|am2|%d|am3|%d|am4|%d|am5|%d|am6|%d|am7|%d|am8|%d|am9|%d|un1|%d|un2|%d|un3|%d|v|%s|", 101, static_cast<int>(m_ggi), m_uid, xp, matches, kills, deaths, wins, headshots, maxDistance, cash, rewards, armor1, armor2, armor3, ammo1, ammo2, ammo3, ammo4, ammo5, ammo6, ammo7, ammo8, ammo9, unlock1, unlock2, unlock3, version);
    else
        sprintf(request, "g|%d|i|%d|u|%s|xp|%d|mp|%d|kill|%d|death|%d|win|%d|hd|%d|md|%d|cash|%d|rwd|%d|ar1|%d|ar2|%d|ar3|%d|am1|%d|am2|%d|am3|%d|am4|%d|am5|%d|am6|%d|am7|%d|am8|%d|am9|%d|un1|%d|un2|%d|un3|%d|", 101, static_cast<int>(m_ggi), m_uid, xp, matches, kills, deaths, wins, headshots, maxDistance, cash, rewards, armor1, armor2, armor3, ammo1, ammo2, ammo3, ammo4, ammo5, ammo6, ammo7, ammo8, ammo9, unlock1, unlock2, unlock3);
    return SendByGet(request);
}

bool XPlayerLeaderBoard::UploadProgress(
    int cash, int rewards, int armor1, int armor2, int armor3, int ammo1, int ammo2, int ammo3, int ammo4, int ammo5, int ammo6, int ammo7, int ammo8, int ammo9, int unlock1, int unlock2, int unlock3, char *version)
{
    m_leaderboardState = 2;
    char request[4096];
    XP_API_MEMSET(request, 0, sizeof(request));
    if (version)
        sprintf(request, "g|%d|i|%d|u|%s|cash|%d|rwd|%d|ar1|%d|ar2|%d|ar3|%d|am1|%d|am2|%d|am3|%d|am4|%d|am5|%d|am6|%d|am7|%d|am8|%d|am9|%d|un1|%d|un2|%d|un3|%d|v|%s|", 101, static_cast<int>(m_ggi), m_uid, cash, rewards, armor1, armor2, armor3, ammo1, ammo2, ammo3, ammo4, ammo5, ammo6, ammo7, ammo8, ammo9, unlock1, unlock2, unlock3, version);
    else
        sprintf(request, "g|%d|i|%d|u|%s|cash|%d|rwd|%d|ar1|%d|ar2|%d|ar3|%d|am1|%d|am2|%d|am3|%d|am4|%d|am5|%d|am6|%d|am7|%d|am8|%d|am9|%d|un1|%d|un2|%d|un3|%d|", 101, static_cast<int>(m_ggi), m_uid, cash, rewards, armor1, armor2, armor3, ammo1, ammo2, ammo3, ammo4, ammo5, ammo6, ammo7, ammo8, ammo9, unlock1, unlock2, unlock3);
    return SendByGet(request);
}

__attribute__((no_stack_protector)) bool XPlayerLeaderBoard::UploadScore(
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
        sprintf(request, "g|%d|i|%d|u|%s|xp|%d|mp|%d|kill|%d|death|%d|win|%d|hd|%d|md|%d|v|%s|", 101, static_cast<int>(m_ggi), m_uid, xp, matches, kills, deaths, wins, headshots, maxDistance, version);
    else
        sprintf(request, "g|%d|i|%d|u|%s|xp|%d|mp|%d|kill|%d|death|%d|win|%d|hd|%d|md|%d|", 101, static_cast<int>(m_ggi), m_uid, xp, matches, kills, deaths, wins, headshots, maxDistance);
    return SendByGet(request);
}

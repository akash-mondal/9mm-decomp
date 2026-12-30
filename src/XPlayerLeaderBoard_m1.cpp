#include "game/XPlayerLeaderBoard.h"

extern "C" {
void getValue(char *, char *, int, char);
int XP_API_STRCMP(const char *, const char *);
int XP_API_ATOI(const char *);
int XP_API_STRLEN(const char *);
void XP_API_STRCPY(char *, const char *);
void XP_API_MEMSET(void *, int, unsigned int);
}

void XPlayerLeaderBoard::Base64_decode(const char *input, int length, char *&output, int &outputLength)
{
    if (input == 0) {
        output = 0;
        outputLength = -1;
        return;
    }
    if (length == 0) {
        output = new char[1];
        output[0] = '\0';
        outputLength = 0;
        return;
    }

    delete output;

    char decodeTable[256];
    memset(decodeTable, 0, sizeof(decodeTable));
    decodeTable[0] = -1;
    const char *alphabet = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/";
    for (int index = 0; index < 64; ++index)
        decodeTable[static_cast<signed char>(alphabet[index])] = static_cast<char>(index);

    int padding = input[length - 1] == '=';
    padding += input[length - 2] == '=';
    int encodedLength = length - padding;

    char *decoded = new char[encodedLength];
    memcpy(decoded, input, encodedLength);
    for (int index = 0; index < encodedLength; ++index)
        decoded[index] = decodeTable[static_cast<signed char>(input[index])];

    int decodedLength = (length * 3) / 4 - padding;
    outputLength = decodedLength;
    output = new char[decodedLength];

    int inputIndex = 0;
    int outputIndex = 0;
    while (outputIndex < outputLength - 2 && inputIndex < encodedLength - 3) {
        output[outputIndex] = (decoded[inputIndex] << 2) | ((decoded[inputIndex + 1] >> 4) & 3);
        output[outputIndex + 1] = (decoded[inputIndex + 1] << 4) | ((decoded[inputIndex + 2] >> 2) & 0xf);
        output[outputIndex + 2] = (decoded[inputIndex + 2] << 6) | (decoded[inputIndex + 3] & 0x3f);
        outputIndex += 3;
        inputIndex += 4;
    }
    if (padding != 0 && padding <= 2) {
        output[outputLength - (3 - padding)] =
            (decoded[padding + encodedLength - 4] << 2) |
            ((decoded[encodedLength - (3 - padding)] >> 4) & 3);
        if (padding == 1) {
            output[outputLength - 1] =
                (decoded[encodedLength - 2] << 4) |
                ((decoded[encodedLength - 1] >> 2) & 0xf);
        }
    }

    delete decoded;
}

int XPlayerLeaderBoard::processMyRanking(char *response)
{
    char token[64];
    getValue(response, token, 0, '|');
    if (XP_API_STRCMP(token, "y") != 0) {
        XP_API_STRCMP(token, "n");
        return 0;
    }
    getValue(response, token, 1, '|');
    if (XP_API_STRCMP(token, "n") == 0)
        return 0;
    m_unk_54[4] = XP_API_ATOI(token);
    const int unavailable = -666666;
    if (m_unk_54[4] < 0) {
        m_unk_C8 = 0;
        for (int index = 4; index <= 14; ++index)
            m_unk_54[index] = unavailable;
        m_unk_98[9] = unavailable;
        m_unk_54[15] = unavailable;
        m_unk_98[10] = unavailable;
        m_unk_54[16] = unavailable;
        m_unk_98[11] = unavailable;
        for (int index = 0; index < 9; ++index)
            m_unk_98[index] = unavailable;
        return 0;
    }
    getValue(response, token, 3, '|');
    m_unk_C8 = new char[XP_API_STRLEN(token) + 1];
    XP_API_STRCPY(m_unk_C8, token);
    for (int field = 5; field <= 14; ++field) {
        getValue(response, token, field - 1, '|');
        m_unk_54[field] = XP_API_ATOI(token);
    }
    for (int field = 15; field <= 16; ++field) {
        getValue(response, token, field - 1, '|');
        m_unk_54[field] = XP_API_ATOI(token);
    }
    getValue(response, token, 16, '|');
    m_unk_98[0] = XP_API_ATOI(token);
    for (int field = 1; field <= 8; ++field) {
        getValue(response, token, field + 16, '|');
        m_unk_98[field] = XP_API_ATOI(token);
    }
    getValue(response, token, 25, '|');
    m_unk_98[9] = XP_API_ATOI(token);
    for (int field = 10; field <= 11; ++field) {
        getValue(response, token, field + 16, '|');
        m_unk_98[field] = XP_API_ATOI(token);
    }
    return 0;
}

void XPlayerLeaderBoard::getCurrentPlayerLeaderboardProgress(
    int &wins, int &headshots, int &maxDistance, int &cash, int &rewards, int &armor1, int &armor2, int &armor3, int &ammo1, int &ammo2, int &ammo3, int &ammo4, int &ammo5, int &ammo6, int &ammo7, int &ammo8, int &ammo9, int &unlock1, int &unlock2, int &unlock3)
{
    const bool unavailable = m_unk_54[9] == -666666;
    wins = unavailable ? 0 : m_unk_54[9];
    headshots = unavailable ? 0 : m_unk_54[10];
    maxDistance = unavailable ? 0 : m_unk_54[11];
    cash = unavailable ? 0 : m_unk_54[12];
    rewards = unavailable ? 0 : m_unk_54[13];
    armor1 = unavailable ? 0 : m_unk_54[14];
    armor2 = unavailable ? 0 : m_unk_54[15];
    armor3 = unavailable ? 0 : m_unk_54[16];
    ammo1 = unavailable ? 0 : m_unk_98[0];
    ammo2 = unavailable ? 0 : m_unk_98[1];
    ammo3 = unavailable ? 0 : m_unk_98[2];
    ammo4 = unavailable ? 0 : m_unk_98[3];
    ammo5 = unavailable ? 0 : m_unk_98[4];
    ammo6 = unavailable ? 0 : m_unk_98[5];
    ammo7 = unavailable ? 0 : m_unk_98[6];
    ammo8 = unavailable ? 0 : m_unk_98[7];
    ammo9 = unavailable ? 0 : m_unk_98[8];
    unlock1 = unavailable ? 0 : m_unk_98[9];
    unlock2 = unavailable ? 0 : m_unk_98[10];
    unlock3 = unavailable ? 0 : m_unk_98[11];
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
        sprintf(request, "g|%d|i|%d|u|%s|xp|%d|mp|%d|kill|%d|death|%d|win|%d|hd|%d|md|%d|v|%s|", 101, static_cast<int>(m_ggi), m_uid, xp, matches, kills, deaths, wins, headshots, maxDistance, version);
    else
        sprintf(request, "g|%d|i|%d|u|%s|xp|%d|mp|%d|kill|%d|death|%d|win|%d|hd|%d|md|%d|", 101, static_cast<int>(m_ggi), m_uid, xp, matches, kills, deaths, wins, headshots, maxDistance);
    return SendByGet(request);
}

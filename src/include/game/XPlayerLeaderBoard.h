#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/GLXPlayerWebComponent.h"

// size 0xEC
struct XPlayerLeaderBoard : GLXPlayerWebComponent {
    virtual ~XPlayerLeaderBoard(); // slot +0x00 0x133e36
    virtual void Update(); // slot +0x08 0x132f28
    virtual bool OnUpdateSuccess(int); // slot +0x1C 0x133b94
    virtual bool OnUpdateFailure(int); // slot +0x20 0x132f04

    XPlayerLeaderBoard(); // 0x133128
    int getCurrentPlayerLeaderboardPosition(); // 0x131db8
    void getCurrentPlayerLeaderboardProgress(int &, int &, int &, int &, int &, int &, int &, int &, int &, int &, int &, int &, int &, int &, int &, int &, int &, int &, int &, int &); // 0x131dd0
    int getCurrentPlayerLeaderboardHeadshots(); // 0x131f6c
    int getCurrentPlayerLeaderboardMatches(); // 0x131f84
    int getCurrentPlayerLeaderboardXP(); // 0x131f9c
    int getCurrentPlayerLeaderboardKills(); // 0x131fb4
    int getCurrentPlayerLeaderboardDeaths(); // 0x131fcc
    int getLeaderboardState(); // 0x131fe4
    int getLeaderboardSize(); // 0x131ff0
    bool getLeaderboardEntry(int, char *&, int &, int &, int &, int &, int &); // 0x132008
    wchar_t *getLeaderboardEntryPlayerPosition(int); // 0x132072
    boost::intrusive_ptr<glitch::video::ITexture> getCurrentPlayerLeaderboardAvatar(); // 0x132094
    void Base64_decode(const char *, int, char *&, int &); // 0x1320b2
    int processMyRanking(char *); // 0x132390
    bool SendGetRankingAround(int, int); // 0x13280c
    bool SendGetRankingTop(int, int, int); // 0x1328c6
    bool UploadAll(int, int, int, int, int, int, int, int, int, int, int, int, int, int, int, int, int, int, int, int, int, int, int, int, char *); // 0x13298c
    bool UploadProgress(int, int, int, int, int, int, int, int, int, int, int, int, int, int, int, int, int, char *); // 0x132be0
    bool UploadScore(int, int, int, int, int, int, int, char *); // 0x132d92
    void DeleteAvatars(); // 0x132f32
    void clearLeaderboard(); // 0x132f7e
    int processRankingAround(char *); // 0x1332da
    int processRanking(char *); // 0x133636
    void setCurrentPlayerLeaderboardAvatar(boost::intrusive_ptr<glitch::video::ITexture>); // 0x133ce0

    GLXPlayerHttp *m_glxPlayerHttp; // +0x20
    char *m_unk_24; // +0x24
    char pad_28[20]; // +0x28
    int m_leaderboardState; // +0x3C
    int m_unk_40; // +0x40
    char **m_unk_44; // +0x44
    char **m_unk_48; // +0x48
    int *m_unk_4C; // +0x4C
    int *m_unk_50; // +0x50
    union { int m_unk_54[17]; struct { int *m_unk_54List; int *m_unk_58; int *m_unk_5C; boost::intrusive_ptr<glitch::video::ITexture> *m_unk_60; int m_unk_64Values[13]; }; }; // +0x54
    int m_unk_98[12]; char *m_unk_C8; boost::intrusive_ptr<glitch::video::ITexture> m_unk_CC; int m_unk_D0[7]; // +0x98
};
SIZE_IS(XPlayerLeaderBoard, 0xEC);
AT(XPlayerLeaderBoard, m_glxPlayerHttp, 0x20);
AT(XPlayerLeaderBoard, m_unk_48, 0x48);
AT(XPlayerLeaderBoard, m_unk_98, 0x98);

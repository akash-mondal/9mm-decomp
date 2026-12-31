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
    int getLeaderboardEntryPlayerPosition(int); // 0x132072
    boost::intrusive_ptr<glitch::video::ITexture> getCurrentPlayerLeaderboardAvatar(); // 0x132094
    void Base64_decode(const char *, int, char *&, int &); // 0x1320b2
    void processMyRanking(char *); // 0x132390
    bool SendGetRankingAround(int, int); // 0x13280c
    bool SendGetRankingTop(int, int, int); // 0x1328c6
    bool UploadAll(int, int, int, int, int, int, int, int, int, int, int, int, int, int, int, int, int, int, int, int, int, int, int, int, char *); // 0x13298c
    bool UploadProgress(int, int, int, int, int, int, int, int, int, int, int, int, int, int, int, int, int, char *); // 0x132be0
    bool UploadScore(int, int, int, int, int, int, int, char *); // 0x132d92
    void DeleteAvatars(); // 0x132f32
    void clearLeaderboard(); // 0x132f7e
    void processRankingAround(char *); // 0x1332da
    void processRanking(char *); // 0x133636
    void setCurrentPlayerLeaderboardAvatar(boost::intrusive_ptr<glitch::video::ITexture>); // 0x133ce0

    int m_leaderboardState; // +0x3C
    int m_unk_40; // +0x40
    char **m_unk_44; // +0x44
    char **m_unk_48; // +0x48
    int *m_unk_4C; // +0x4C
    int *m_unk_50; // +0x50
    int *m_unk_54; // +0x54
    int *m_unk_58; // +0x58
    int *m_unk_5C; // +0x5C
    boost::intrusive_ptr<glitch::video::ITexture> *m_unk_60; // +0x60
    int m_unk_64; // +0x64, own position; the next nine are the own results
    int m_unk_68; // +0x68, experience
    int m_unk_6C; // +0x6C, matches
    int m_unk_70; // +0x70, kills
    int m_unk_74; // +0x74, deaths
    int m_unk_78; // +0x78, wins
    int m_unk_7C; // +0x7C, headshots
    int m_unk_80; // +0x80, longest distance
    int m_unk_84; // +0x84, cash
    int m_unk_88; // +0x88, rewards
    int m_unk_8C[3]; // +0x8C, armor
    int m_unk_98[9]; // +0x98, ammunition
    int m_unk_BC[3]; // +0xBC, unlocked weapons
    char *m_unk_C8; // +0xC8, own name
    boost::intrusive_ptr<glitch::video::ITexture> m_unk_CC; // +0xCC
    int m_unk_D0[7]; // +0xD0, results that are being uploaded
};
SIZE_IS(XPlayerLeaderBoard, 0xEC);
AT(XPlayerLeaderBoard, m_glxPlayerHttp, 0x20);
AT(XPlayerLeaderBoard, m_unk_48, 0x48);
AT(XPlayerLeaderBoard, m_unk_98, 0x98);

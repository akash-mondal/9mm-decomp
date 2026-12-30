#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/GLXPlayerWebComponent.h"

// size 0x124
struct GLXPlayerUser : GLXPlayerWebComponent {
    virtual ~GLXPlayerUser(); // slot +0x00 0x20ecfe
    virtual bool OnUpdateSuccess(int); // slot +0x1C 0x20e6b8

    GLXPlayerUser(); // 0x20ef66
    int getNumberUserGameList(); // 0x20c04c
    wchar_t *getUserGameName(int); // 0x20c05a
    int getUserAvatarData(); // 0x20c078
    void clearUserInformation(); // 0x20c088
    void clearAvatarList(); // 0x20c19c
    void clearUserState(); // 0x20c28e
    void clearUserGameList(); // 0x20c2ea
    void processUserChatWarning(char *); // 0x20c3cc
    void processPromoAttachment(char *); // 0x20c44e
    void processRssAttachment(char *); // 0x20c4a2
    void processGetPromo_RSS(char *); // 0x20c4f6
    void processGetADV_RSS(char *); // 0x20c582
    void processUserTrophyIcon(char *); // 0x20c60e
    void processUserGameIcon(char *); // 0x20c742
    int processUserAvatarList(char *); // 0x20c874
    void processUserData(char *); // 0x20cb58
    void processDownloadAvatar(char *); // 0x20ccb6
    void processUserAvatar(char *); // 0x20ce2e
    void processUserBestScore(char *); // 0x20d1ec
    void processUserInformation(char *); // 0x20d312
    int processUserState(char *); // 0x20d896
    void processUserGameList(char *); // 0x20ddf8
    void processUserReputation(char *); // 0x20e180
    bool sendSetUserState(int); // 0x20e3b6
    bool sendDownloadUserAvatar(char *); // 0x20e4ae
    bool sendGetUserAvatar(char *, bool); // 0x20e56e

    GLXPlayerHttp *m_glxPlayerHttp; // +0x20
    char pad_24[24]; // +0x24
    int m_unk_3C; // +0x3C
    glitch::core::stringw *m_unk_40; // +0x40
    glitch::core::stringw *m_unk_44; // +0x44
    int m_unk_48; // +0x48
    glitch::core::stringw *m_unk_4C; // +0x4C
    bool m_unk_50; // +0x50
    glitch::core::stringw *m_unk_54; // +0x54
    glitch::core::stringw *m_unk_58; // +0x58
    glitch::core::stringw *m_unk_5C; // +0x5C
    bool m_unk_60; // +0x60
    glitch::core::stringw *m_unk_64; // +0x64
    int m_unk_68; // +0x68
    int m_unk_6C; // +0x6C
    glitch::core::stringw *m_unk_70; // +0x70
    glitch::core::stringw *m_unk_74; // +0x74
    glitch::core::stringw *m_unk_78; // +0x78
    int m_numberUserGameList; // +0x7C
    int m_unk_80; // +0x80
    int m_unk_84; // +0x84
    glitch::core::stringw *m_unk_88; // +0x88
    double m_unk_8C; // +0x8C
    int m_unk_94; // +0x94
    int m_unk_98; // +0x98
    char pad_9C[4]; // +0x9C
    int m_unk_A0; // +0xA0
    glitch::core::stringw *m_unk_A4; // +0xA4
    glitch::core::stringw *m_unk_A8; // +0xA8
    glitch::core::stringw *m_unk_AC; // +0xAC
    glitch::core::stringw *m_unk_B0; // +0xB0
    int m_userAvatarData; // +0xB4
    glitch::core::stringw *m_unk_B8; // +0xB8
    glitch::core::stringw *m_unk_BC; // +0xBC
    glitch::core::stringw *m_unk_C0; // +0xC0
    int m_unk_C4; // +0xC4
    int m_unk_C8; // +0xC8
    int m_unk_CC; // +0xCC
    int m_unk_D0; // +0xD0
    char pad_D4[12]; // +0xD4
    int m_unk_E0; // +0xE0
    std::vector<channel> m_unk_E4; // +0xE4
    int m_unk_F0; // +0xF0
    std::vector<channel> m_unk_F4; // +0xF4
    int m_unk_100; // +0x100
    glitch::core::stringw *m_unk_104; // +0x104
    glitch::core::stringw *m_unk_108; // +0x108
    glitch::core::stringw *m_unk_10C; // +0x10C
    int m_unk_110; // +0x110
    glitch::core::stringw *m_unk_114; // +0x114
    int m_unk_118; // +0x118
    int m_unk_11C; // +0x11C
    char pad_120[4]; // +0x120
};
SIZE_IS(GLXPlayerUser, 0x124);
AT(GLXPlayerUser, m_glxPlayerHttp, 0x20);
AT(GLXPlayerUser, m_unk_A0, 0xA0);
AT(GLXPlayerUser, m_unk_11C, 0x11C);

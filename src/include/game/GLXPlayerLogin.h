#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/GLXPlayerWebComponent.h"

// size 0x110
struct GLXPlayerLogin : GLXPlayerWebComponent {
    virtual ~GLXPlayerLogin(); // slot +0x00 0x2186ba
    virtual void Update(); // slot +0x08 0x2189a2
    virtual bool OnUpdateSuccess(int); // slot +0x1C 0x2189c2
    virtual bool OnUpdateFailure(int); // slot +0x20 0x218164

    GLXPlayerLogin(); // 0x218824
    bool SendGetLobbyServer(); // 0x2174f6
    bool SendKeepAlive(); // 0x2175aa
    void processApplePushServer(char *); // 0x21765e
    bool sendRegister(char *, char *, char *, char *, bool, char *, bool, char *, bool); // 0x21793e
    bool SendLogin(char *, char *, char *, int, char *, char *, bool, char *); // 0x217c2e
    void clearProductInfo(); // 0x21823e
    void processGetProductInfo(char *); // 0x2182d0
    void KeepAlive(); // 0x218970

    int m_unk_3C; // +0x3C
    bool m_unk_40; // +0x40
    int m_unk_44; // +0x44
    char *m_unk_48; // +0x48
    int m_unk_4C; // +0x4C
    char *m_unk_50; // +0x50
    int m_unk_54; // +0x54
    char *m_unk_58; // +0x58
    char *m_unk_5C; // +0x5C
    char *m_unk_60; // +0x60
    int m_unk_64; // +0x64
    int *m_unk_68; // +0x68
    int *m_unk_6C; // +0x6C
    char **m_unk_70; // +0x70
    char *m_unk_74; // +0x74
    char *m_unk_78; // +0x78
    char *m_unk_7C; // +0x7C
    char *m_unk_80; // +0x80
    char *m_unk_84; // +0x84
    char *m_unk_88; // +0x88
    int m_unk_8C; // +0x8C
    char m_unk_90[128]; // +0x90
};
SIZE_IS(GLXPlayerLogin, 0x110);
AT(GLXPlayerLogin, m_glxPlayerHttp, 0x20);
AT(GLXPlayerLogin, m_unk_60, 0x60);
AT(GLXPlayerLogin, m_unk_8C, 0x8C);

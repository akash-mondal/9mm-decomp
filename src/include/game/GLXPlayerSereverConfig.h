#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/GLXPlayerWebComponent.h"

// size 0x44
struct GLXPlayerSereverConfig : GLXPlayerWebComponent {
    virtual ~GLXPlayerSereverConfig(); // slot +0x00 0x212000
    virtual void Update(); // slot +0x08 0x212fde
    virtual bool OnUpdateSuccess(int); // slot +0x1C 0x2133e2
    virtual bool OnUpdateFailure(int); // slot +0x20 0x212718
    virtual int LoadConfig(); // slot +0x24 0x21198e

    GLXPlayerSereverConfig(const char *, unsigned long); // 0x212066
    static unsigned long GetGgi(); // 0x21192e
    static int GetGameVersion(); // 0x211940
    void GetCurTimeDate(GameDate *); // 0x211952
    int VerNumber2Int(int &, std::string); // 0x21216a
    int SaveServerConfig(); // 0x21238a
    static int GetValue(const char *); // 0x2125be
    static void GetGameMinVersion(); // 0x21265e
    static void GetGameLatestVersion(); // 0x212680
    static int GetPhpVer(); // 0x2126a2
    static int GetXPlayerURL(); // 0x2126c4
    bool loadConfigFromLocal(); // 0x2128b2
    int SendGetServerConfig(int &); // 0x2130e2

    static unsigned char s_emptyUrl[30]; // 0x51a6e2
    static unsigned char s_GameVersion[52]; // 0x51a700
    static bool m_isConfigured; // 0x51a6e1
    static bool s_isLoadConfig; // 0x51a6e0
    static unsigned long m_webConfig_ggi; // 0x51a734
    static unsigned char s_urlMap[24]; // 0x598700

    GLXPlayerHttp *m_glxPlayerHttp; // +0x20
    int m_unk_24; // +0x24
    char pad_28[4]; // +0x28
    bool m_unk_2C; // +0x2C
    char pad_2D[7]; // +0x2D
    int m_unk_34; // +0x34
    int m_unk_38; // +0x38
    glitch::core::stringw *m_unk_3C; // +0x3C
    glitch::core::stringw *m_unk_40; // +0x40
};
SIZE_IS(GLXPlayerSereverConfig, 0x44);
AT(GLXPlayerSereverConfig, m_glxPlayerHttp, 0x20);
AT(GLXPlayerSereverConfig, m_unk_34, 0x34);
AT(GLXPlayerSereverConfig, m_unk_40, 0x40);

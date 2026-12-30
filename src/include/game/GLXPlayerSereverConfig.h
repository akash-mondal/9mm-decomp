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
    static char *GetGameVersion(); // 0x211940
    void GetCurTimeDate(GameDate *); // 0x211952
    char VerNumber2Int(int &, std::string); // 0x21216a
    int SaveServerConfig(); // 0x21238a
    static const char *GetValue(const char *); // 0x2125be
    static const char *GetGameMinVersion(); // 0x21265e
    static const char *GetGameLatestVersion(); // 0x212680
    static const char *GetPhpVer(); // 0x2126a2
    static const char *GetXPlayerURL(); // 0x2126c4
    bool loadConfigFromLocal(); // 0x2128b2
    bool SendGetServerConfig(int &); // 0x2130e2

    static char s_emptyUrl[30]; // 0x51a6e2
    static char s_GameVersion[50]; // 0x51a700
    static bool m_isConfigured; // 0x51a6e1
    static bool s_isLoadConfig; // 0x51a6e0
    static unsigned long m_webConfig_ggi; // 0x51a734
    static std::map<std::string, std::string> s_urlMap; // 0x598700

    GameDate *m_unk_3C; // +0x3C
    GameDate *m_unk_40; // +0x40
};
SIZE_IS(GLXPlayerSereverConfig, 0x44);
AT(GLXPlayerSereverConfig, m_glxPlayerHttp, 0x20);
AT(GLXPlayerSereverConfig, m_unk_34, 0x34);
AT(GLXPlayerSereverConfig, m_unk_40, 0x40);

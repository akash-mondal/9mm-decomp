#pragma once
#include "std.h"
#include "fwd.h"
#include "game/SourceRoot.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

// The spelling of the path in the assertion follows the #include of the original file.
#ifndef XPLAYER_MANAGER_H
#define XPLAYER_MANAGER_H "../../src/IO/Network/XPlayerManager/XPlayerManager.h"
#endif

// size 0xF8
struct XPlayerManager {
    XPlayerManager(); // 0x13465c
    bool IsLessThanMinVersion(); // 0x134058
    const char *GetGameVersion(); // 0x13407c
    const char *GetGameMinVersion(); // 0x134086
    const char *GetGameLatestVersion(); // 0x134090
    int SaveProfile(); // 0x13409a
    int LoadProfile(); // 0x1340c2
    bool IsAvailable(); // 0x134618
    void Init(); // 0x134e12
    void Update(); // 0x134e9a

    static XPlayerManager *Singleton; // 0x518c58
    static XPlayerManager *GetInstance()
    {
        if (!Singleton)
            printf("assert %s failed(%d) %s\n", "0 != Singleton", 201, SOURCE_ROOT XPLAYER_MANAGER_H);
        return Singleton;
    }

    COnline *m_online; // +0x0
    CLobbySkin *m_unk_4; // +0x4
    CGLLive *m_cglLive; // +0x8
    CServerConfig *m_serverConfig; // +0xC
    bool m_unk_10; // +0x10
    bool m_unk_11; // +0x11
    union {
        char pad_12[230]; // +0x12
        struct {
            char m_userName[64]; // +0x12
            char m_password[166]; // +0x52
        };
    };
};
SIZE_IS(XPlayerManager, 0xF8);
AT(XPlayerManager, m_online, 0x0);
AT(XPlayerManager, m_serverConfig, 0xC);
AT(XPlayerManager, m_unk_11, 0x11);

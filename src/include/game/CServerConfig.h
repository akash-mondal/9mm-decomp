#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/GLXPlayerObserver.h"

// size 0x10
struct CServerConfig : GLXPlayerObserver {
    virtual void OnNetworkError(); // slot +0x00 0x133f70
    virtual void OnRequestTimeout(int); // slot +0x04 0x133f86
    virtual void OnRequestSuccess(int, char *, int); // slot +0x08 0x133fa2
    virtual void OnRequestFailure(int, int); // slot +0x0C 0x133fbe
    virtual ~CServerConfig(); // slot +0x14 0x1341c4

    void Update(); // 0x133f34
    __attribute__((optimize("no-stack-protector"))) bool Configure(); // 0x134554

    int m_unk_4; // +0x4
    GLXPlayerWebComponent *m_unk_8; // +0x8
    int m_unk_C; // +0xC
};
SIZE_IS(CServerConfig, 0x10);
AT(CServerConfig, m_unk_4, 0x4);
AT(CServerConfig, m_unk_8, 0x8);
AT(CServerConfig, m_unk_C, 0xC);

#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/Thread.h"

extern "C" int XP_API_GET_TIME();

struct GLXPlayerPingTimer {
    GLXPlayerPingTimer(int interval) { m_interval = interval; m_startTime = 0; }
    void Start() { m_startTime = XP_API_GET_TIME(); }
    bool IsExpired() { return XP_API_GET_TIME() - m_startTime >= m_interval; }

    int m_startTime; // +0x0
    int m_interval; // +0x4
};

// size about 0x34 (never allocated alone)
struct GLXPlayerPing : Thread {
    virtual ~GLXPlayerPing(); // slot +0x00 0x216dfc
    virtual int Prepare(); // slot +0x08 0x21747e
    virtual bool Kernel(); // slot +0x0C 0x2172d0
    virtual bool Finish(); // slot +0x10 0x216dea

    GLXPlayerPing(const char *, int); // 0x21716a
    int WaitForEchoReply(int); // 0x216e98
    int RecvEchoReply(); // 0x216f22
    int SendEchoRequest(); // 0x217074

    char *m_unk_C; // +0xC
    const char *m_unk_10; // +0x10
    int m_unk_14; // +0x14
    CIPhoneSocket *m_ciPhoneSocket; // +0x18
    int m_unk_1C; // +0x1C
    char pad_20[4]; // +0x20
    int m_unk_24; // +0x24
    GLXPlayerPingTimer *m_unk_28; // +0x28
    GLXPlayerPingTimer *m_unk_2C; // +0x2C
    int m_unk_30; // +0x30
};
SIZE_IS(GLXPlayerPing, 0x34); // estimated
AT(GLXPlayerPing, m_unk_C, 0xC);
AT(GLXPlayerPing, m_unk_1C, 0x1C);
AT(GLXPlayerPing, m_unk_30, 0x30);

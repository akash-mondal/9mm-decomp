#pragma once
#include "game/SourceRoot.h"
#include <cstdio>
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

// size 0xDACC
struct TrackingLogEntry {
    int m_0;
    int m_4;
    int m_8;
    int m_C;
    int m_10;
    int m_14;
    int m_18;
    int m_1C;
    int m_20;
    int m_24;
    int m_28;
    int m_2C;
    int m_30;
    int m_34;
};

struct TrackingLog {
    TrackingLog(); // 0x1b1c30
    void LoadLog(); // 0x1b1594
    void SaveLog(); // 0x1b1676
    static void TrackingLogCallback(char *); // 0x1b1766
    void AddEntry(int, int, int, int, int, int, int, int, int, int, int, int, int); // 0x1b1a4c
    void SendData(); // 0x1b1cea

    static unsigned char m_szRecievedResponse[32]; // 0x5982e0
    static TrackingLog *Singleton[2]; // 0x519098
    static TrackingLog *GetInstance()
    {
        if (!Singleton[0])
            printf("assert %s failed(%d) %s\n", "0 != Singleton", 67, SOURCE_ROOT "../../src/Game/Progress/TrackingLog.h");
        return Singleton[0];
    }

    glitch::core::stringc m_unk_0; // +0x0
    union {
        TrackingLogEntry m_entries[1000];
        struct {
            int m_unk_4; // +0x4
            int m_unk_8; // +0x8
            char pad_C[48]; // +0xC
            int m_unk_3C; // +0x3C
            char pad_40[55940]; // +0x40
        };
    };
    int m_unk_DAC4; // +0xDAC4
    int m_unk_DAC8; // +0xDAC8
};
SIZE_IS(TrackingLog, 0xDACC);
AT(TrackingLog, m_unk_0, 0x0);
AT(TrackingLog, m_unk_3C, 0x3C);
AT(TrackingLog, m_unk_DAC8, 0xDAC8);

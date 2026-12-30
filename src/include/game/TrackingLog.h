#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

// size 0xDACC
struct TrackingLog {
    TrackingLog(); // 0x1b1c30
    void LoadLog(); // 0x1b1594
    void SaveLog(); // 0x1b1676
    static void TrackingLogCallback(char *); // 0x1b1766
    void AddEntry(int, int, int, int, int, int, int, int, int, int, int, int, int); // 0x1b1a4c
    void SendData(); // 0x1b1cea

    static unsigned char m_szRecievedResponse[32]; // 0x5982e0
    static TrackingLog *Singleton[2]; // 0x519098

    glitch::core::stringc m_unk_0; // +0x0
    int m_unk_4; // +0x4
    int m_unk_8; // +0x8
    char pad_C[48]; // +0xC
    int m_unk_3C; // +0x3C
    char pad_40[55940]; // +0x40
    int m_unk_DAC4; // +0xDAC4
    int m_unk_DAC8; // +0xDAC8
};
SIZE_IS(TrackingLog, 0xDACC);
AT(TrackingLog, m_unk_0, 0x0);
AT(TrackingLog, m_unk_3C, 0x3C);
AT(TrackingLog, m_unk_DAC8, 0xDAC8);

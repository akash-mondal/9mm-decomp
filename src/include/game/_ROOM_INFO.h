#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

// size about 0x24 (never allocated alone)
struct _ROOM_INFO {
    _ROOM_INFO()
    {
        m_unk_C = 1;
        m_unk_D = 0;
        m_unk_E = 12;
        m_unk_1C = 0;
        m_unk_10 = -1;
        m_unk_0 = -1;
        m_unk_4 = 0;
        m_unk_8 = 0;
        m_unk_20 = 0;
    }
    HEADER_INLINE ~_ROOM_INFO(); // 0x1319d4

    int m_unk_0; // +0x0
    char *m_unk_4; // +0x4
    char *m_unk_8; // +0x8
    unsigned char m_unk_C; // +0xC
    unsigned char m_unk_D; // +0xD
    unsigned char m_unk_E; // +0xE
    int m_unk_10; // +0x10
    int m_unk_14; // +0x14
    int m_unk_18; // +0x18
    unsigned char m_unk_1C; // +0x1C
    char *m_unk_20; // +0x20
};
SIZE_IS(_ROOM_INFO, 0x24); // estimated
AT(_ROOM_INFO, m_unk_0, 0x0);
AT(_ROOM_INFO, m_unk_E, 0xE);
AT(_ROOM_INFO, m_unk_20, 0x20);

#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

// size not seen
struct SockUtility {
    static void threadGetHostByNameProcess(void *); // 0x20f854
    static bool GetHostByName(char *); // 0x20f98e

    static unsigned char m_threadId[8]; // 0x51a6b8
    static unsigned char m_hostTable[40]; // 0x51a680
    static int m_hostTableLen; // 0x51a6a8
    static int m_gethostbynameState; // 0x51a6ac
    static unsigned char m_gethostbynametimeStart[8]; // 0x51a6b0
};

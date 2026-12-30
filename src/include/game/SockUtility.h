#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

// size not seen
struct SockHostEntry;
struct SockTime64 {
    int m_low;
    int m_high;
};

struct SockUtility {
    static void threadGetHostByNameProcess(void *); // 0x20f854
    static SockHostEntry *GetHostByName(char *); // 0x20f98e

    static pthread_t m_threadId; // 0x51a6b8
    static SockHostEntry *m_hostTable[10]; // 0x51a680
    static volatile int m_hostTableLen; // 0x51a6a8
    static volatile int m_gethostbynameState; // 0x51a6ac
    static SockTime64 m_gethostbynametimeStart; // 0x51a6b0
};

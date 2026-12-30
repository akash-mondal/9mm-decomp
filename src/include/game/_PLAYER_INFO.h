#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

// size about 0x10 (never allocated alone)
struct _PLAYER_INFO {
    HEADER_INLINE ~_PLAYER_INFO(); // 0x131980

    char *m_unk_0; // +0x0
    int m_unk_4; // +0x4
    bool m_unk_8; // +0x8
    int m_unk_C; // +0xC
};
SIZE_IS(_PLAYER_INFO, 0x10); // estimated
AT(_PLAYER_INFO, m_unk_0, 0x0);
AT(_PLAYER_INFO, m_unk_C, 0xC);

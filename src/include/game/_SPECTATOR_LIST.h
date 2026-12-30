#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/_PLAYER_INFO.h"

// size about 0x18 (never allocated alone)
struct _SPECTATOR_LIST {
    HEADER_INLINE _SPECTATOR_LIST(); // 0x131cb4
    HEADER_INLINE ~_SPECTATOR_LIST(); // 0x131ce4
    HEADER_INLINE void PopFront(); // 0x131c76

    std::list<_PLAYER_INFO *> m_unk_0; // +0x0
    _PLAYER_INFO *m__PLAYER_INFO; // +0x8
    char pad_C[12]; // +0xC
};
SIZE_IS(_SPECTATOR_LIST, 0x18); // estimated
AT(_SPECTATOR_LIST, m_unk_0, 0x0);
AT(_SPECTATOR_LIST, m__PLAYER_INFO, 0x8);

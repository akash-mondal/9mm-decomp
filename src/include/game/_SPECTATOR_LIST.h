#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/_PLAYER_INFO.h"

// size about 0x18 (never allocated alone)
struct _SPECTATOR_LIST {
    BODY_INLINE _SPECTATOR_LIST() // 0x131cb4
    {
        m_unk_0.clear();
    }
    BODY_INLINE ~_SPECTATOR_LIST() // 0x131ce4
    {
        if (!m_unk_0.empty())
            PopFront();
    }
    void PushBack(_PLAYER_INFO *player) { m_unk_0.push_back(player); }
    HEADER_INLINE void PopFront(); // 0x131c76

    std::list<_PLAYER_INFO *> m_unk_0; // +0x0
    char m_unk_8[16]; // +0x8
};
SIZE_IS(_SPECTATOR_LIST, 0x18); // estimated
AT(_SPECTATOR_LIST, m_unk_0, 0x0);
AT(_SPECTATOR_LIST, m_unk_8, 0x8);

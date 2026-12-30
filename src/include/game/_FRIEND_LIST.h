#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

// size about 0x18 (never allocated alone)
struct _FRIEND_LIST {
    HEADER_INLINE void Reset(int); // 0x131a26
    HEADER_INLINE _FRIEND_LIST &operator=(const _FRIEND_LIST &); // 0x131b38
    HEADER_INLINE wchar_t *SetFriendName(char *); // 0x134f38
    HEADER_INLINE void PackFriendList(); // 0x135022

    int m_unk_0; // +0x0
    int m_unk_4; // +0x4
    glitch::core::stringw *m_unk_8; // +0x8
    glitch::core::stringw *m_unk_C; // +0xC
    unsigned long m_unk_10; // +0x10
    int m_unk_14; // +0x14
};
SIZE_IS(_FRIEND_LIST, 0x18); // estimated
AT(_FRIEND_LIST, m_unk_0, 0x0);
AT(_FRIEND_LIST, m_unk_C, 0xC);
AT(_FRIEND_LIST, m_unk_14, 0x14);

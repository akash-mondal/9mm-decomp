#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

// size 0x14
struct _PLAYER_INFO {
    _PLAYER_INFO()
    {
        m_unk_0 = 0;
        m_unk_4 = 0;
        m_unk_C = 0;
        m_unk_8 = 0;
        m_unk_10 = 0xFF;
    }
    BODY_INLINE ~_PLAYER_INFO() // 0x131980
    {
        if (m_unk_0)
        {
            operator delete(reinterpret_cast<void *>(m_unk_0));
            m_unk_0 = 0;
        }
        if (m_unk_4)
        {
            operator delete(reinterpret_cast<void *>(m_unk_4));
            m_unk_4 = 0;
        }
        if (m_unk_C)
        {
            operator delete(reinterpret_cast<void *>(m_unk_C));
            m_unk_C = 0;
        }
        m_unk_8 = 0;
    }

    char *m_unk_0; // +0x0
    char *m_unk_4; // +0x4
    unsigned char m_unk_8; // +0x8
    char *m_unk_C; // +0xC
    unsigned char m_unk_10; // +0x10
};
SIZE_IS(_PLAYER_INFO, 0x14);
AT(_PLAYER_INFO, m_unk_0, 0x0);
AT(_PLAYER_INFO, m_unk_C, 0xC);

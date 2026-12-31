#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

namespace gameswf {
// size 0x10
struct membuf {
    membuf(); // 0x43041e
    ~membuf(); // 0x4304ea
    static int capacity(int); // 0x430402
    void reserve(int); // 0x43045e
    HEADER_INLINE void resize(int); // 0x435bfe
    FORCE_INLINE unsigned char &operator[](int index) { return static_cast<unsigned char *>(m_unk_8)[index]; }
    FORCE_INLINE const unsigned char &operator[](int index) const { return static_cast<const unsigned char *>(m_unk_8)[index]; }
    FORCE_INLINE void append(unsigned char value)
    {
        const int old_size = m_unk_0;
        const int new_size = old_size + 1;
        if (new_size < m_unk_4)
            m_unk_0 = new_size;
        else
            resize(new_size);
        static_cast<unsigned char *>(m_unk_8)[old_size] = value;
    }

    int m_unk_0; // +0x0
    int m_unk_4; // +0x4
    void *m_unk_8; // +0x8
    bool m_unk_C; // +0xC
    char pad_D[3]; // +0xD
};
}
SIZE_IS(gameswf::membuf, 0x10);
AT(gameswf::membuf, m_unk_0, 0x0);
AT(gameswf::membuf, m_unk_C, 0xC);

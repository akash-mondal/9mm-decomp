#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "vox/Mutex.h"

namespace vox {
// size 0x88
struct VoxThread {
    ~VoxThread(); // 0x1dcd40
    VoxThread(void (*)(void *, void *), void *, void *, const char *); // 0x1dcd6c
    void Stop(); // 0x1dccf8
    void _Update(); // 0x1dce78

    void (*m_unk_0)(void *, void *); // +0x0
    void *m_unk_4; // +0x4
    void *m_unk_8; // +0x8
    vox::Mutex m_mutex; // +0xC
    bool m_unk_38; // +0x38
    bool m_unk_39; // +0x39
    double m_unk_3C; // +0x3C
    int m_unk_44; // +0x44
    int m_unk_48; // +0x48
    unsigned short m_unk_4C; // +0x4C
    char pad_4E[53]; // +0x4E
    bool m_unk_83; // +0x83
    int m_unk_84; // +0x84
};
}
SIZE_IS(vox::VoxThread, 0x88);
AT(vox::VoxThread, m_unk_0, 0x0);
AT(vox::VoxThread, m_unk_3C, 0x3C);
AT(vox::VoxThread, m_unk_84, 0x84);

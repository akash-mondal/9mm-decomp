#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

namespace gameswf {
// size 0x28
struct tu_file {
    tu_file(void *, int (*)(void *, int, void *), int (*)(const void *, int, void *), int (*)(int, void *), int (*)(void *), int (*)(const void *), bool (*)(void *), int (*)(void *)); // 0x4357c2
    tu_file(const char *, const char *); // 0x435800
    ~tu_file(); // 0x435bb6
    void read_fully(gameswf::membuf *, int); // 0x4358fa

    void *m_unk_0; // +0x0
    int m_unk_4; // +0x4
    int (*m_unk_8)(void *, int, void *); // +0x8
    int (*m_unk_C)(const void *, int, void *); // +0xC
    int (*m_unk_10)(int, void *); // +0x10
    int (*m_unk_14)(void *); // +0x14
    int (*m_unk_18)(const void *); // +0x18
    bool (*m_unk_1C)(void *); // +0x1C
    int (*m_unk_20)(void *); // +0x20
    int m_unk_24; // +0x24
};
}
SIZE_IS(gameswf::tu_file, 0x28);
AT(gameswf::tu_file, m_unk_0, 0x0);
AT(gameswf::tu_file, m_unk_14, 0x14);
AT(gameswf::tu_file, m_unk_24, 0x24);

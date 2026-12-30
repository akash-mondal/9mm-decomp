#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

// size about 0x10 (never allocated alone)
struct SCustomPakFileEntry {
    bool operator<(const SCustomPakFileEntry &other) const { return strcmp(m_unk_8, other.m_unk_8) < 0; }

    int m_unk_0; // +0x0
    int m_unk_4; // +0x4
    char *m_unk_8; // +0x8
    int m_unk_C; // +0xC
};
SIZE_IS(SCustomPakFileEntry, 0x10); // estimated
AT(SCustomPakFileEntry, m_unk_0, 0x0);
AT(SCustomPakFileEntry, m_unk_C, 0xC);

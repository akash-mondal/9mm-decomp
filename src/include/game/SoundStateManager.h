#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

// size about 0x10 (never allocated alone)
struct SoundStateManager {
    SoundStateManager() : m_unk_0(false) {}
    std::string GetInteractiveMusicState(const std::string &) const; // 0x15df58
    static SoundStateManager *GetInstance(); // 0x15dfcc
    void EnableActionState(bool); // 0x15e00c
    void Reset(); // 0x15e22c
    void OnInteractiveMusicStateChange(const std::string &, const std::string &); // 0x15e2d2

    static SoundStateManager *m_instance; // 0x518e30

    bool m_unk_0; // +0x0
    std::vector<std::pair<std::string, std::string> > m_unk_4; // +0x4
};
SIZE_IS(SoundStateManager, 0x10); // estimated
AT(SoundStateManager, m_unk_0, 0x0);
AT(SoundStateManager, m_unk_4, 0x4);

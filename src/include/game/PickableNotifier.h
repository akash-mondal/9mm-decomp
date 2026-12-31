#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

// size about 0x34 (never allocated alone)
struct PickableNotifier {
    PickableNotifier(); // 0x76ad8
    ~PickableNotifier(); // 0x76bc2
    void Enable(bool); // 0x76788
    int Update(); // 0x767fc
    void PickNotify(int, int); // 0x769be

    std::deque<std::pair<int, std::string> > m_unk_0; // +0x0
    int m_unk_28[3]; // +0x28
};
SIZE_IS(PickableNotifier, 0x34); // estimated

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
    int PickNotify(int, int); // 0x769be

    char pad_0[8]; // +0x0
    int m_unk_8; // +0x8
    char pad_C[12]; // +0xC
    int m_unk_18; // +0x18
    char pad_1C[24]; // +0x1C
};
SIZE_IS(PickableNotifier, 0x34); // estimated
AT(PickableNotifier, m_unk_8, 0x8);
AT(PickableNotifier, m_unk_18, 0x18);

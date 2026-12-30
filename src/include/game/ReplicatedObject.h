#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

// size 0x8
struct ReplicatedObject {
    ReplicatedObject(int id, int time) : m_replicatedObject(id), m_unk_4(time) {}

    int m_replicatedObject; // +0x0
    int m_unk_4; // +0x4
};
SIZE_IS(ReplicatedObject, 0x8);
AT(ReplicatedObject, m_replicatedObject, 0x0);
AT(ReplicatedObject, m_unk_4, 0x4);

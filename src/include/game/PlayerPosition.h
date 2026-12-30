#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/core/vector3d.h"

// size 0x10
struct PlayerPosition {
    PlayerPosition() {}
    PlayerPosition(const glitch::core::vector3df &position, int time) : m_unk_0(position), m_unk_C(time) {}

    glitch::core::vector3df m_unk_0; // +0x0
    int m_unk_C; // +0xC
};
SIZE_IS(PlayerPosition, 0x10);
AT(PlayerPosition, m_unk_0, 0x0);
AT(PlayerPosition, m_unk_C, 0xC);

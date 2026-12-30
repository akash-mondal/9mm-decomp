#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/core/vector3d.h"

// size 0x10
struct SCollisionTriangleInfo {

    glitch::core::vector3df m_unk_0; // +0x0
    unsigned char m_unk_C; // +0xC
};
SIZE_IS(SCollisionTriangleInfo, 0x10);
AT(SCollisionTriangleInfo, m_unk_0, 0x0);
AT(SCollisionTriangleInfo, m_unk_C, 0xC);

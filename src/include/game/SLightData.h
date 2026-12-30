#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/core/vector3d.h"

// size 0x1C
struct SLightData {

    int m_unk_0; // +0x0
    glitch::core::vector3df m_unk_4; // +0x4
    float m_unk_10; // +0x10
    float m_unk_14; // +0x14
    int m_unk_18; // +0x18
};
SIZE_IS(SLightData, 0x1C);
AT(SLightData, m_unk_0, 0x0);
AT(SLightData, m_unk_18, 0x18);

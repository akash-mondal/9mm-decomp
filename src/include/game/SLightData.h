#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/core/vector3d.h"

// size 0x1C
struct SLightData {
    SLightData() : m_position(0.0f, 0.0f, 0.0f), m_color(0.0f, 0.0f, 0.0f) {}

    glitch::core::vector3df m_position; // +0x0
    glitch::core::vector3df m_color; // +0xC
    float m_intensity; // +0x18
};
SIZE_IS(SLightData, 0x1C);
AT(SLightData, m_position, 0x0);
AT(SLightData, m_intensity, 0x18);

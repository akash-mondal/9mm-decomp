#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/core/vector3d.h"
#include "glitch/video/SColor.h"

// size 0x84
struct FpsParticle {
    glitch::core::vector3df m_position; // +0x0
    glitch::core::vector3df m_unk_C; // +0xC
    glitch::core::vector3df m_direction; // +0x18
    unsigned int m_startTime; // +0x24
    unsigned int m_endTime; // +0x28
    glitch::video::SColor m_color; // +0x2C
    glitch::video::SColor m_startColor; // +0x30
    glitch::core::vector3df m_startDirection; // +0x34
    float m_angle; // +0x40
    float m_spin; // +0x44
    float m_startAngle; // +0x48
    float m_unk_4C; // +0x4C
    glitch::core::vector3df m_rotation; // +0x50
    glitch::core::vector3df m_rotationOffset; // +0x5C
    float m_width; // +0x68
    float m_height; // +0x6C
    float m_deltaWidth; // +0x70
    float m_deltaHeight; // +0x74
    float m_startWidth; // +0x78
    float m_startHeight; // +0x7C
    float m_unk_80; // +0x80
};
SIZE_IS(FpsParticle, 0x84);
AT(FpsParticle, m_startTime, 0x24);
AT(FpsParticle, m_angle, 0x40);
AT(FpsParticle, m_rotation, 0x50);
AT(FpsParticle, m_width, 0x68);

#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/core/vector2d.h"
#include "glitch/core/vector3d.h"
#include "glitch/video/SColor.h"

namespace glitch { namespace ps {
// size about 0x9C (never allocated alone)
struct GNPSParticle {
    GNPSParticle() // 0x3c9438
        : m_color(255, 255, 255, 255), m_textureUX(1.0f), m_textureUY(0.0f), m_textureU(0.0f), m_textureVX(0.0f), m_textureVY(1.0f), m_textureV(0.0f),
          m_uvMin(0.0f, 0.0f), m_uvMax(1.0f, 1.0f), m_animOffset(0.0f), m_animLength(0.0f) {}

    glitch::core::vector3df m_position; // +0x0
    glitch::core::vector3df m_velocity; // +0xC
    glitch::core::vector3df m_direction; // +0x18
    glitch::video::SColor m_color; // +0x24
    float m_textureUX; // +0x28
    float m_textureUY; // +0x2C
    float m_textureU; // +0x30
    float m_textureVX; // +0x34
    float m_textureVY; // +0x38
    float m_textureV; // +0x3C
    glitch::core::vector2df m_uvMin; // +0x40
    glitch::core::vector2df m_uvMax; // +0x48
    float m_animOffset; // +0x50
    float m_animLength; // +0x54
    float m_age; // +0x58
    float m_life; // +0x5C
    float m_size; // +0x60
    float m_targetSize; // +0x64
    float m_unk_68; // +0x68
    float m_spinTime; // +0x6C
    float m_angle; // +0x70
    glitch::core::vector3df m_spinAxis; // +0x74
    float m_startAngle; // +0x80
    float m_targetSpinTime; // +0x84
    glitch::core::vector3df m_pivot; // +0x88
    float m_motionRandom; // +0x94
    float m_depth; // +0x98
};
}}
SIZE_IS(glitch::ps::GNPSParticle, 0x9C); // estimated
AT(glitch::ps::GNPSParticle, m_position, 0x0);
AT(glitch::ps::GNPSParticle, m_uvMax, 0x48);
AT(glitch::ps::GNPSParticle, m_depth, 0x98);

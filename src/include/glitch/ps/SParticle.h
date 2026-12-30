#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/core/vector3d.h"
#include "glitch/video/SColor.h"

namespace glitch { namespace ps {
// size about 0x64 (never allocated alone)
struct SParticle {
    SParticle() : m_color(255, 255, 255, 255), m_textureUX(1.0f), m_textureUY(0.0f), m_textureU(0.0f), m_textureVX(0.0f), m_textureVY(1.0f), m_textureV(0.0f), m_animOffset(0.0f), m_animLength(0.0f) {}

    glitch::core::vector3df m_position; // +0x0
    glitch::core::vector3df m_velocity; // +0xC
    glitch::video::SColor m_color; // +0x18
    float m_textureUX; // +0x1C
    float m_textureUY; // +0x20
    float m_textureU; // +0x24
    float m_textureVX; // +0x28
    float m_textureVY; // +0x2C
    float m_textureV; // +0x30
    float m_animOffset; // +0x34
    float m_animLength; // +0x38
    float m_age; // +0x3C
    float m_life; // +0x40
    float m_size; // +0x44
    float m_targetSize; // +0x48
    float m_spinTime; // +0x4C
    float m_angle; // +0x50
    glitch::core::vector3df m_spinAxis; // +0x54, axis of the spin
    float m_depth; // +0x60, square of the distance to the camera, the sort key
};
}}
SIZE_IS(glitch::ps::SParticle, 0x64); // estimated
AT(glitch::ps::SParticle, m_position, 0x0);
AT(glitch::ps::SParticle, m_textureV, 0x30);
AT(glitch::ps::SParticle, m_depth, 0x60);

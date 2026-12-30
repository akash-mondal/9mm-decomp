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
    SParticle() : m_unk_18(255, 255, 255, 255), m_unk_1C(1.0f), m_unk_20(0.0f), m_unk_24(0.0f), m_unk_28(0.0f), m_unk_2C(1.0f), m_unk_30(0.0f), m_unk_34(0.0f), m_unk_38(0.0f) {}

    glitch::core::vector3df m_unk_0; // +0x0
    glitch::core::vector3df m_unk_C; // +0xC
    glitch::video::SColor m_unk_18; // +0x18
    float m_unk_1C; // +0x1C
    float m_unk_20; // +0x20
    float m_unk_24; // +0x24
    float m_unk_28; // +0x28
    float m_unk_2C; // +0x2C
    float m_unk_30; // +0x30
    float m_unk_34; // +0x34
    float m_unk_38; // +0x38
    float m_unk_3C; // +0x3C
    float m_unk_40; // +0x40
    float m_unk_44; // +0x44
    float m_unk_48; // +0x48
    float m_unk_4C; // +0x4C
    float m_unk_50; // +0x50
    glitch::core::vector3df m_unk_54; // +0x54, axis of the spin
    float m_unk_60; // +0x60, square of the distance to the camera, the sort key
};
}}
SIZE_IS(glitch::ps::SParticle, 0x64); // estimated
AT(glitch::ps::SParticle, m_unk_0, 0x0);
AT(glitch::ps::SParticle, m_unk_30, 0x30);
AT(glitch::ps::SParticle, m_unk_60, 0x60);

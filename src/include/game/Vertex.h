#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/video/SColor.h"

// size 0x18
struct Vertex {
    Vertex() : m_unk_0(0.0f), m_unk_4(0.0f), m_unk_C(0.0f), m_unk_10(0.0f), m_unk_14(0.0f) {}
    FORCE_INLINE void setPosition(float x, float y, float z)
    {
        m_unk_C = x;
        m_unk_10 = y;
        m_unk_14 = z;
    }
    FORCE_INLINE void setTextureCoords(float u, float v)
    {
        m_unk_0 = u;
        m_unk_4 = v;
    }

    float m_unk_0; // +0x0
    float m_unk_4; // +0x4
    glitch::video::SColor m_unk_8; // +0x8
    float m_unk_C; // +0xC
    float m_unk_10; // +0x10
    float m_unk_14; // +0x14
};
SIZE_IS(Vertex, 0x18);
AT(Vertex, m_unk_0, 0x0);
AT(Vertex, m_unk_14, 0x14);

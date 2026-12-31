#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

namespace glitch { namespace video {
// size about 0xC (never allocated alone)
struct SColorHSL {
    SColorHSL(float hue = 0.0f, float saturation = 0.0f, float luminance = 0.0f) : m_unk_0(hue), m_unk_4(saturation), m_unk_8(luminance) {} // inlined everywhere

    HEADER_INLINE unsigned int toRGB1(float, float, float) const; // 0x2f6f94
    HEADER_INLINE void toRGB(glitch::video::SColor &) const; // 0x2f706a

    float m_unk_0; // +0x0
    float m_unk_4; // +0x4
    float m_unk_8; // +0x8
};
}}

// from Irrlicht 1.5, SColor.h
HEADER_INLINE void glitch::video::SColorHSL::toRGB(glitch::video::SColor &color) const
{
    if (m_unk_4 == 0.0f) // grey
    {
        const unsigned char c = (unsigned char)(m_unk_8 * 255.0f);
        color.setRed(c);
        color.setGreen(c);
        color.setBlue(c);
        return;
    }

    float rm2;

    if (m_unk_8 <= 0.5f)
        rm2 = m_unk_8 + m_unk_8 * m_unk_4;
    else
        rm2 = m_unk_8 + m_unk_4 - m_unk_8 * m_unk_4;

    const float rm1 = 2.0f * m_unk_8 - rm2;

    color.setRed(toRGB1(rm1, rm2, m_unk_0 + (120.0f * core::DEGTORAD)));
    color.setGreen(toRGB1(rm1, rm2, m_unk_0));
    color.setBlue(toRGB1(rm1, rm2, m_unk_0 - (120.0f * core::DEGTORAD)));
}

HEADER_INLINE unsigned int glitch::video::SColorHSL::toRGB1(float rm1, float rm2, float rh) const
{
    while (rh > 2.f * core::PI)
        rh -= 2.f * core::PI;

    while (rh < 0.f)
        rh += 2.f * core::PI;

    if (rh < 60.0f * core::DEGTORAD)
        rm1 = rm1 + (rm2 - rm1) * rh / (60.0f * core::DEGTORAD);
    else if (rh < 180.0f * core::DEGTORAD)
        rm1 = rm2;
    else if (rh < 240.0f * core::DEGTORAD)
        rm1 = rm1 + (rm2 - rm1) * ((240.0f * core::DEGTORAD) - rh) / (60.0f * core::DEGTORAD);

    return (unsigned int)(rm1 * 255.f);
}
SIZE_IS(glitch::video::SColorHSL, 0xC); // estimated
AT(glitch::video::SColorHSL, m_unk_0, 0x0);
AT(glitch::video::SColorHSL, m_unk_8, 0x8);

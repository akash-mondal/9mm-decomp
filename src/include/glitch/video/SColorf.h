#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/core/irrMath.h"
#include "glitch/video/SColor.h"

namespace glitch { namespace video {
// size not seen
struct SColorf {
    // inlined everywhere in the original (from Irrlicht 1.5.1); the fields are red, green, blue, alpha
    FORCE_INLINE SColorf(float r = 0.f, float g = 0.f, float b = 0.f, float a = 1.f) : m_unk_0(r), m_unk_4(g), m_unk_8(b), m_unk_C(a) {}
    FORCE_INLINE SColorf(SColor c)
    {
        const float inv = 1.0f / 255.0f;
        m_unk_0 = c.getRed() * inv;
        m_unk_4 = c.getGreen() * inv;
        m_unk_8 = c.getBlue() * inv;
        m_unk_C = c.getAlpha() * inv;
    }
    FORCE_INLINE SColor toSColor() const
    {
        SColor color;
        color.set((int)(m_unk_C * 255.0f), (int)(m_unk_0 * 255.0f), (int)(m_unk_4 * 255.0f), (int)(m_unk_8 * 255.0f));
        return color;
    }
    FORCE_INLINE void set(float r, float g, float b) { m_unk_0 = r; m_unk_4 = g; m_unk_8 = b; }
    FORCE_INLINE void set(float a, float r, float g, float b) { m_unk_C = a; m_unk_0 = r; m_unk_4 = g; m_unk_8 = b; }
    FORCE_INLINE SColorf getInterpolated(const SColorf &other, float d) const
    {
        d = core::clamp(d, 0.f, 1.f);
        const float inv = 1.0f - d;
        return SColorf(other.m_unk_0 * inv + m_unk_0 * d, other.m_unk_4 * inv + m_unk_4 * d, other.m_unk_8 * inv + m_unk_8 * d, other.m_unk_C * inv + m_unk_C * d);
    }
    FORCE_INLINE float getRed() const { return m_unk_0; }
    FORCE_INLINE float getGreen() const { return m_unk_4; }
    FORCE_INLINE float getBlue() const { return m_unk_8; }
    FORCE_INLINE float getAlpha() const { return m_unk_C; }

    // real functions of the program
    HEADER_INLINE bool equals(const glitch::video::SColorf &, float) const; // 0x3730be

    float m_unk_0; // +0x0
    float m_unk_4; // +0x4
    float m_unk_8; // +0x8
    float m_unk_C; // +0xC
};
}}
AT(glitch::video::SColorf, m_unk_0, 0x0);
AT(glitch::video::SColorf, m_unk_C, 0xC);

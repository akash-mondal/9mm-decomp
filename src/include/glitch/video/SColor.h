#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

namespace glitch { namespace video {
#pragma pack(push, 1) // stands at odd offsets in several classes
struct SColor {
    // inlined everywhere in the original (from Irrlicht 1.5.0, but with four bytes in the order red, green, blue, alpha; the constructor takes bytes)
    FORCE_INLINE SColor() {} // leaves the colour unset
    FORCE_INLINE SColor(unsigned char a, unsigned char r, unsigned char g, unsigned char b)
    {
        Red = r;
        Green = g;
        Blue = b;
        Alpha = a;
    }
    FORCE_INLINE SColor(const unsigned char (&bytes)[4]) { __builtin_memcpy(this, bytes, 4); } // SColor{{r, g, b, a}}
    FORCE_INLINE explicit SColor(unsigned int value) { set(value, value >> 8, value >> 16, value >> 24); } // the bytes alpha, red, green, blue
    FORCE_INLINE unsigned int getAlpha() const { return Alpha; }
    FORCE_INLINE unsigned int getRed() const { return Red; }
    FORCE_INLINE unsigned int getGreen() const { return Green; }
    FORCE_INLINE unsigned int getBlue() const { return Blue; }
    FORCE_INLINE void setAlpha(unsigned int a) { Alpha = (unsigned char)a; }
    FORCE_INLINE void setRed(unsigned int r) { Red = (unsigned char)r; }
    FORCE_INLINE void setGreen(unsigned int g) { Green = (unsigned char)g; }
    FORCE_INLINE void setBlue(unsigned int b) { Blue = (unsigned char)b; }
    FORCE_INLINE void set(unsigned int a, unsigned int r, unsigned int g, unsigned int b)
    {
        Alpha = (unsigned char)a;
        Blue = (unsigned char)b;
        Green = (unsigned char)g;
        Red = (unsigned char)r;
    }
    FORCE_INLINE float getLuminance() const { return 0.3f * getRed() + 0.59f * getGreen() + 0.11f * getBlue(); }
    FORCE_INLINE unsigned int getAverage() const { return (getRed() + getGreen() + getBlue()) / 3; }
    FORCE_INLINE unsigned int raw() const { return *reinterpret_cast<const unsigned int *>(this); } // the four bytes as stored
    FORCE_INLINE bool operator==(const SColor &other) const { return raw() == other.raw(); }
    FORCE_INLINE bool operator!=(const SColor &other) const { return raw() != other.raw(); }
    FORCE_INLINE bool operator<(const SColor &other) const { return raw() < other.raw(); }

    // real functions of the program
    HEADER_INLINE glitch::video::SColor getInterpolated(const glitch::video::SColor &, float) const; // 0x28be4

    unsigned char Red; // +0x0
    unsigned char Green; // +0x1
    unsigned char Blue; // +0x2
    unsigned char Alpha; // +0x3
};
#pragma pack(pop)
}}
AT(glitch::video::SColor, Red, 0x0);

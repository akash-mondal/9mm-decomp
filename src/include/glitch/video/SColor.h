#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

namespace glitch { namespace video {
#pragma pack(push, 1) // stands at odd offsets in several classes
struct SColor {
    // inlined everywhere in the original (from Irrlicht 1.5.1, but the four bytes are stored as red, green, blue, alpha)
    FORCE_INLINE SColor() {} // leaves the colour unset
    FORCE_INLINE SColor(unsigned int a, unsigned int r, unsigned int g, unsigned int b)
    {
        c[0] = (unsigned char)r;
        c[1] = (unsigned char)g;
        c[2] = (unsigned char)b;
        c[3] = (unsigned char)a;
    }
    FORCE_INLINE SColor(const unsigned char (&bytes)[4]) { __builtin_memcpy(c, bytes, 4); } // SColor{{r, g, b, a}}
    FORCE_INLINE unsigned int getAlpha() const { return c[3]; }
    FORCE_INLINE unsigned int getRed() const { return c[0]; }
    FORCE_INLINE unsigned int getGreen() const { return c[1]; }
    FORCE_INLINE unsigned int getBlue() const { return c[2]; }
    FORCE_INLINE void setAlpha(unsigned int a) { c[3] = (unsigned char)a; }
    FORCE_INLINE void setRed(unsigned int r) { c[0] = (unsigned char)r; }
    FORCE_INLINE void setGreen(unsigned int g) { c[1] = (unsigned char)g; }
    FORCE_INLINE void setBlue(unsigned int b) { c[2] = (unsigned char)b; }
    FORCE_INLINE void set(unsigned int a, unsigned int r, unsigned int g, unsigned int b)
    {
        c[3] = (unsigned char)a;
        c[2] = (unsigned char)b;
        c[1] = (unsigned char)g;
        c[0] = (unsigned char)r;
    }
    FORCE_INLINE float getLuminance() const { return 0.3f * getRed() + 0.59f * getGreen() + 0.11f * getBlue(); }
    FORCE_INLINE unsigned int getAverage() const { return (getRed() + getGreen() + getBlue()) / 3; }
    FORCE_INLINE unsigned int raw() const { return *reinterpret_cast<const unsigned int *>(c); } // the four bytes as stored
    FORCE_INLINE bool operator==(const SColor &other) const { return raw() == other.raw(); }
    FORCE_INLINE bool operator!=(const SColor &other) const { return raw() != other.raw(); }
    FORCE_INLINE bool operator<(const SColor &other) const { return raw() < other.raw(); }

    // real functions of the program
    HEADER_INLINE glitch::video::SColor getInterpolated(const glitch::video::SColor &, float) const; // 0x28be4

    union {
        struct {
            unsigned char Red, Green, Blue, Alpha;
        };
        unsigned char c[4]; // +0x0
        unsigned int color;
    };
};
#pragma pack(pop)
}}
AT(glitch::video::SColor, c, 0x0);

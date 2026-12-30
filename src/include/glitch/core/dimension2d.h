#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/core/irrMath.h"

namespace glitch { namespace core {
// size not seen, from glitch::core::dimension2d<unsigned int>
template<typename T0> struct dimension2d {
    // inlined everywhere in the original (from Irrlicht 1.5.1)
    FORCE_INLINE dimension2d() : Width(0), Height(0) {}
    FORCE_INLINE dimension2d(const T0& width, const T0& height) : Width(width), Height(height) {}
    FORCE_INLINE bool operator==(const dimension2d<T0>& other) const { return core::equals(Width, other.Width) && core::equals(Height, other.Height); }
    FORCE_INLINE bool operator!=(const dimension2d<T0>& other) const { return ! (*this == other); }
    FORCE_INLINE dimension2d<T0>& set(const T0& width, const T0& height) { Width = width; Height = height; return *this; }
    FORCE_INLINE dimension2d<T0>& operator/=(const T0& scale) { Width /= scale; Height /= scale; return *this; }
    FORCE_INLINE dimension2d<T0> operator/(const T0& scale) const { return dimension2d<T0>(Width/scale, Height/scale); }
    FORCE_INLINE dimension2d<T0>& operator*=(const T0& scale) { Width *= scale; Height *= scale; return *this; }
    FORCE_INLINE dimension2d<T0> operator*(const T0& scale) const { return dimension2d<T0>(Width*scale, Height*scale); }
    FORCE_INLINE dimension2d<T0>& operator+=(const dimension2d<T0>& other) { Width += other.Width; Height += other.Height; return *this; }
    FORCE_INLINE dimension2d<T0>& operator-=(const dimension2d<T0>& other) { Width -= other.Width; Height -= other.Height; return *this; }
    FORCE_INLINE dimension2d<T0> operator+(const dimension2d<T0>& other) const { return dimension2d<T0>(Width+other.Width, Height+other.Height); }
    FORCE_INLINE T0 getArea() const { return Width*Height; }
    FORCE_INLINE dimension2d<T0> getOptimalSize( bool requirePowerOfTwo=true, bool requireSquare=false, bool larger=true) const
    {
        unsigned int i=1;
        unsigned int j=1;
        if (requirePowerOfTwo)
        {
            while (i<(unsigned int)Width)
                i<<=1;
            if (!larger && i!=1 && i!=(unsigned int)Width)
                i>>=1;
            while (j<(unsigned int)Height)
                j<<=1;
            if (!larger && j!=1 && j!=(unsigned int)Height)
                j>>=1;
        }
        else
        {
            i=(unsigned int)Width;
            j=(unsigned int)Height;
        }
        if (requireSquare)
        {
            if ((larger && (i>j)) || (!larger && (i<j)))
                j=i;
            else
                i=j;
        }
        return dimension2d<T0>((T0)i,(T0)j);
    }
    FORCE_INLINE dimension2d<T0> getInterpolated(const dimension2d<T0>& other, float d) const
    {
        T0 inv = (T0) (1.0f - d);
        return dimension2d<T0>(other.Width*inv + Width*d, other.Height*inv + Height*d);
    }

    T0 Width; // +0x0
    T0 Height; // +0x4
};
}}

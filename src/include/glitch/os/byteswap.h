#pragma once
#include "glitch/core/aabbox3d.h"
#include "glitch/core/vector3d.h"

namespace glitch { namespace os {
template<typename T0> glitch::core::aabbox3d<T0> byteswap(const glitch::core::aabbox3d<T0> &); // 0x3379fb
template<typename T0> glitch::core::vector3d<T0> byteswap(const glitch::core::vector3d<T0> &); // 0x3b1c7a

// numbers of two and four bytes, only inlined in the original
FORCE_INLINE unsigned int byteswap(const unsigned int &value)
{
    const char *source = reinterpret_cast<const char *>(&value);
    char target[4] = {0};
    target[0] = source[3];
    target[1] = source[2];
    target[2] = source[1];
    target[3] = source[0];
    return *reinterpret_cast<unsigned int *>(target);
}
FORCE_INLINE unsigned short byteswap(const unsigned short &value)
{
    const char *source = reinterpret_cast<const char *>(&value);
    char target[2] = {0};
    target[0] = source[1];
    target[1] = source[0];
    return *reinterpret_cast<unsigned short *>(target);
}
FORCE_INLINE unsigned long long byteswap(const unsigned long long &value)
{
    union { // numbers of eight bytes are mostly double
        double real;
        unsigned long long integer;
    } result;
    const char *source = reinterpret_cast<const char *>(&value);
    char *target = reinterpret_cast<char *>(&result);
    for (unsigned int i = 0; i < sizeof(value); ++i)
        target[i] = source[sizeof(value) - 1 - i];
    return result.integer;
}
FORCE_INLINE float byteswap(const float &value)
{
    const char *source = reinterpret_cast<const char *>(&value);
    char target[4] = {0};
    target[0] = source[3];
    target[1] = source[2];
    target[2] = source[1];
    target[3] = source[0];
    return *reinterpret_cast<float *>(target);
}
}}

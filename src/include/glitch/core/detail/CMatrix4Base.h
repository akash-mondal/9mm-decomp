#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

namespace glitch { namespace core { namespace detail {
// size about 0x44 (never allocated alone), from glitch::core::detail::CMatrix4Base<float>
template<typename T0> struct CMatrix4Base {
    FORCE_INLINE CMatrix4Base() {}
    FORCE_INLINE CMatrix4Base(T0 m15, T0 m14, T0 m13, T0 m12, T0 m11, T0 m10, T0 m9, T0 m8, T0 m7, T0 m6, T0 m5, T0 m4, T0 m3, T0 m2, T0 m1, T0 m0) { M[15] = m15; M[14] = m14; M[13] = m13; M[12] = m12; M[11] = m11; M[10] = m10; M[9] = m9; M[8] = m8; M[7] = m7; M[6] = m6; M[5] = m5; M[4] = m4; M[3] = m3; M[2] = m2; M[1] = m1; M[0] = m0; definitelyIdentityMatrix = false; }
    HEADER_INLINE glitch::core::detail::CMatrix4Base<T0> *setbyproduct_nocheck(const glitch::core::detail::CMatrix4Base<T0> &, const glitch::core::detail::CMatrix4Base<T0> &); // 0x22f50
    HEADER_INLINE glitch::core::detail::CMatrix4Base<T0> *multEq(const glitch::core::detail::CMatrix4Base<T0> &); // 0x23432
    HEADER_INLINE glitch::core::detail::CMatrix4Base<T0> mult(const glitch::core::detail::CMatrix4Base<T0> &) const; // 0xed4b4
    HEADER_INLINE void setbyproduct(const glitch::core::detail::CMatrix4Base<T0> &, const glitch::core::detail::CMatrix4Base<T0> &); // 0x33c986
    HEADER_INLINE glitch::core::detail::CMatrix4Base<T0> *mult34(const glitch::core::detail::CMatrix4Base<T0> &, glitch::core::detail::CMatrix4Base<T0> &) const; // 0x365248

    T0 M[16]; // +0x0
    bool definitelyIdentityMatrix; // +0x40
};
}}}

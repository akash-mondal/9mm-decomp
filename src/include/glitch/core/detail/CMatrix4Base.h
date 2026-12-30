#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

namespace glitch { namespace core { namespace detail {
// size about 0x44 (never allocated alone), from glitch::core::detail::CMatrix4Base<float>
template<typename T0> struct CMatrix4Base {
    HEADER_INLINE glitch::core::detail::CMatrix4Base<T0> *setbyproduct_nocheck(const glitch::core::detail::CMatrix4Base<T0> &, const glitch::core::detail::CMatrix4Base<T0> &); // 0x22f50
    HEADER_INLINE glitch::core::detail::CMatrix4Base<T0> *multEq(const glitch::core::detail::CMatrix4Base<T0> &); // 0x23432
    HEADER_INLINE glitch::core::CMatrix4<T0> mult(const glitch::core::detail::CMatrix4Base<T0> &) const; // 0xed4b4
    HEADER_INLINE void setbyproduct(const glitch::core::detail::CMatrix4Base<T0> &, const glitch::core::detail::CMatrix4Base<T0> &); // 0x33c986
    HEADER_INLINE glitch::core::detail::CMatrix4Base<T0> *mult34(const glitch::core::detail::CMatrix4Base<T0> &, glitch::core::detail::CMatrix4Base<T0> &) const; // 0x365248

    T0 m_unk_0; // +0x0
    T0 m_unk_4; // +0x4
    T0 m_unk_8; // +0x8
    T0 m_unk_C; // +0xC
    T0 m_unk_10; // +0x10
    T0 m_unk_14; // +0x14
    T0 m_unk_18; // +0x18
    T0 m_unk_1C; // +0x1C
    T0 m_unk_20; // +0x20
    T0 m_unk_24; // +0x24
    T0 m_unk_28; // +0x28
    T0 m_unk_2C; // +0x2C
    T0 m_unk_30; // +0x30
    T0 m_unk_34; // +0x34
    T0 m_unk_38; // +0x38
    T0 m_unk_3C; // +0x3C
    bool m_unk_40; // +0x40
    char pad_41[3]; // +0x41
};
}}}

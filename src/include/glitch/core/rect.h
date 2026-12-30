#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

namespace glitch { namespace core {
// size 0x10, from glitch::core::recti
template<typename T0> struct rect {
    rect() = default;
    rect(T0 x, T0 y, T0 x2, T0 y2) : m_unk_0(x), m_unk_4(y), m_unk_8(x2), m_unk_C(y2) {}
    rect(const rect &other) : m_unk_0(other.m_unk_0), m_unk_4(other.m_unk_4), m_unk_8(other.m_unk_8), m_unk_C(other.m_unk_C) {}

    bool constrainTo(const glitch::core::rect<T0> &); // 0x3020e0

    T0 m_unk_0; // +0x0
    T0 m_unk_4; // +0x4
    T0 m_unk_8; // +0x8
    T0 m_unk_C; // +0xC
};
}}

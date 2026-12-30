#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

namespace glitch {
// base of classes without virtual functions that count their references
template<typename T0> struct ISharedObject {
    ISharedObject() : m_unk_0(0) {}

    void grab() const { ++m_unk_0; }
    HEADER_INLINE void drop() const; // 0x32a586

    mutable int m_unk_0; // +0x0
};
}

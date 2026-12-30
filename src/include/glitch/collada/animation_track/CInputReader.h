#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

namespace glitch { namespace collada { namespace animation_track {
// size about 0xC (never allocated alone), from glitch::collada::animation_track::CInputReader<short, float, 4>
template<typename T0, typename T1, int T2> struct CInputReader {
    struct Cookie;
    HEADER_INLINE CInputReader(const glitch::collada::SAnimationAccessor &); // 0x2bc892
    HEADER_INLINE typename glitch::collada::animation_track::CInputReader<T0, T1, T2>::Cookie *get(int, int, typename glitch::collada::animation_track::CInputReader<T0, T1, T2>::Cookie *); // 0x2ba87c

    int m_unk_0; // +0x0
    int m_unk_4; // +0x4
    int m_unk_8; // +0x8
};
}}}

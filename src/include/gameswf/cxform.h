#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "gameswf/rgba.h"

namespace gameswf {
// size about 0x20 (never allocated alone)
struct cxform {
    HEADER_INLINE cxform(); // 0x45b30
    gameswf::rgba transform(gameswf::rgba) const; // 0x42da58
    void clamp(); // 0x42dbde
    void read_rgba(gameswf::stream *); // 0x42deb0
    void read_rgb(gameswf::stream *); // 0x42e0dc
    void concatenate(const gameswf::cxform &); // 0x42e512

    static gameswf::cxform identity; // 0x599100

    float m_unk_0; // +0x0
    float m_unk_4; // +0x4
    float m_unk_8; // +0x8
    float m_unk_C; // +0xC
    float m_unk_10; // +0x10
    float m_unk_14; // +0x14
    float m_unk_18; // +0x18
    float m_unk_1C; // +0x1C
};
}
SIZE_IS(gameswf::cxform, 0x20); // estimated
AT(gameswf::cxform, m_unk_0, 0x0);
AT(gameswf::cxform, m_unk_10, 0x10);
AT(gameswf::cxform, m_unk_1C, 0x1C);

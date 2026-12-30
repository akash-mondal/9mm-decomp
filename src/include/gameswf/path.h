#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "gameswf/array.h"
#include "gameswf/edge.h"

namespace gameswf {
// size about 0x28 (never allocated alone)
struct path {
    path(float, float, int, int, int); // 0x418b0e
    path(); // 0x418ea0
    bool point_test(float, float); // 0x417a94
    void tesselate() const; // 0x4187ac
    void tesselate_new() const; // 0x41889c

    int m_unk_0; // +0x0
    int m_unk_4; // +0x4
    int m_unk_8; // +0x8
    float m_unk_C; // +0xC
    float m_unk_10; // +0x10
    gameswf::array<gameswf::edge> m_unk_14; // +0x14
    bool m_unk_24; // +0x24
    char pad_25[3]; // +0x25
};
}
SIZE_IS(gameswf::path, 0x28); // estimated
AT(gameswf::path, m_unk_0, 0x0);
AT(gameswf::path, m_unk_C, 0xC);
AT(gameswf::path, m_unk_24, 0x24);

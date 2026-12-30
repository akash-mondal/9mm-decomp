#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "gameswf/array.h"
#include "gameswf/point.h"

namespace gameswf {
// size 0x3C
struct tesselator_accepter {
    tesselator_accepter(bool, bool, bool); // 0x4237d4
    ~tesselator_accepter(); // 0x423a64
    void callback_combine(double *, void **, float *, void **, gameswf::tesselator_accepter *); // 0x4233c0
    void callback_error(int, gameswf::tesselator_accepter *); // 0x423418
    static void callback_vertex(const void *, gameswf::tesselator_accepter *); // 0x4237a0
    static void callback_end_tris(gameswf::tesselator_accepter *); // 0x423acb
    static void callback_end_strip(gameswf::tesselator_accepter *); // 0x423c9f
    static void callback_begin(int, gameswf::tesselator_accepter *); // 0x423e92
    void end_shape(gameswf::array<gameswf::point> &, gameswf::array<unsigned short> &); // 0x423eb0
    void begin_shape(); // 0x423f3c
    void init(); // 0x423f7a
    void add_point(gameswf::point &); // 0x423fce

    int m_unk_0; // +0x0
    gameswf::array<gameswf::point> m_unk_4; // +0x4
    gameswf::array<gameswf::point> m_unk_14; // +0x14
    gameswf::array<unsigned short> m_unk_24; // +0x24
    bool m_unk_34; // +0x34
    bool m_unk_35; // +0x35
    GLUtesselator *m_glUtesselator; // +0x38
};
}
SIZE_IS(gameswf::tesselator_accepter, 0x3C);
AT(gameswf::tesselator_accepter, m_unk_0, 0x0);
AT(gameswf::tesselator_accepter, m_unk_24, 0x24);
AT(gameswf::tesselator_accepter, m_glUtesselator, 0x38);

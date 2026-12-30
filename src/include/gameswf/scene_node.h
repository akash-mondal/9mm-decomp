#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "gameswf/point.h"

namespace gameswf {
// size about 0x268 (never allocated alone)
struct scene_node {
    bool get_collision_uv(glitch::core::line3df &, gameswf::point &); // 0x442de2
    void update_inverse_transform(); // 0x4436b2
    void get_local_mouse(gameswf::character *, float &, float &); // 0x44388e
    void get_world_mouse(int &, int &); // 0x44392c

    char pad_0[280]; // +0x0
    int m_unk_118; // +0x118
    char pad_11C[12]; // +0x11C
    float m_unk_128; // +0x128
    float m_unk_12C; // +0x12C
    float m_unk_130; // +0x130
    float m_unk_134; // +0x134
    float m_unk_138; // +0x138
    float m_unk_13C; // +0x13C
    float m_unk_140; // +0x140
    float m_unk_144; // +0x144
    float m_unk_148; // +0x148
    char pad_14C[108]; // +0x14C
    unsigned short m_unk_1B8; // +0x1B8
    unsigned short m_unk_1BA; // +0x1BA
    char pad_1BC[2]; // +0x1BC
    unsigned short m_unk_1BE; // +0x1BE
    char pad_1C0[64]; // +0x1C0
    bool m_unk_200; // +0x200
    char pad_201[27]; // +0x201
    gameswf::player *m_player; // +0x21C
    char pad_220[32]; // +0x220
    float m_unk_240; // +0x240
    float m_unk_244; // +0x244
    gameswf::point m_point; // +0x248
    char pad_250[24]; // +0x250
};
}
SIZE_IS(gameswf::scene_node, 0x268); // estimated
AT(gameswf::scene_node, m_unk_118, 0x118);
AT(gameswf::scene_node, m_unk_148, 0x148);
AT(gameswf::scene_node, m_point, 0x248);

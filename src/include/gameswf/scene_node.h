#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "gameswf/point.h"
#include "glitch/core/CMatrix4.h"
#include "glitch/core/line3d.h"
#include "glitch/core/triangle3d.h"
#include "glitch/core/vector3d.h"
#include "glitch/scene/ISceneNode.h"

namespace gameswf {
// size about 0x268 (never allocated alone)
struct scene_node : glitch::scene::ISceneNode {
    bool get_collision_uv(glitch::core::line3df &, gameswf::point &); // 0x442de2
    void update_inverse_transform(); // 0x4436b2
    void get_local_mouse(gameswf::character *, float &, float &); // 0x44388e
    void get_world_mouse(int &, int &); // 0x44392c

    glitch::scene::ISceneNode *m_unk_118; // +0x118
    char pad_11C[12]; // +0x11C
    glitch::core::triangle3d<float> m_triangles[2]; // +0x128, the rectangle that shows the movie
    glitch::core::vector3d<float> m_corners[4]; // +0x170
    char pad_1A0[24]; // +0x1A0
    unsigned short m_cornerIndices[4]; // +0x1B8
    glitch::core::CMatrix4<float> m_lastTransformation; // +0x1C0
    char pad_204[24]; // +0x204
    gameswf::player *m_player; // +0x21C
    char pad_220[32]; // +0x220
    gameswf::point m_lastMouse; // +0x240
    gameswf::point m_point; // +0x248
    char pad_250[16]; // +0x250
};
}
SIZE_IS(gameswf::scene_node, 0x268); // estimated
AT(gameswf::scene_node, m_unk_118, 0x118);
AT(gameswf::scene_node, m_triangles, 0x128);
AT(gameswf::scene_node, m_player, 0x21C);
AT(gameswf::scene_node, m_point, 0x248);

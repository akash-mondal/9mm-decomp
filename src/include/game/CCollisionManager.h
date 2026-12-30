#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/core/triangle3d.h"
#include "glitch/core/vector3d.h"

// size 0xCC
struct CCollisionManager {
    ~CCollisionManager(); // 0x7ca94
    CCollisionManager(); // 0x7d91e
    void ForceCheckZone(CZone *); // 0x7ca86
    bool CollideRayWithZone(const glitch::core::vector3df &, const glitch::core::vector3df &, glitch::core::vector3df &, glitch::core::triangle3df &, ECollisionTypes &, bool, int, bool); // 0x7cb28
    int AddCollisionZone(CZone *); // 0x7cf84
    int GetActiveZoneTriangleCount(); // 0x7cfda
    bool CollideRayWithWorld(const glitch::core::vector3df &, const glitch::core::vector3df &, glitch::core::vector3df &, glitch::core::triangle3df &, ECollisionTypes &, bool, bool); // 0x7d060
    void DrawActiveZoneTriangles(); // 0x7d236
    int CollideRayWithZones(const glitch::core::vector3df &, const glitch::core::vector3df &, glitch::core::vector3df &, glitch::core::triangle3df &, ECollisionTypes &, bool, std::vector<CZone *> &, std::vector<glitch::core::vector3df> &, bool); // 0x7d2de
    void RemoveCollisionObject(int, CCollisionComponent *); // 0x7d694
    void Debug(); // 0x7d762
    void AddCollisionObject(int, CCollisionComponent *); // 0x7d892
    void CollideWithTriangles(); // 0x7daae
    void CollideWithWorld(int, bool); // 0x7e920
    void TransformCollisionTriangles(const glitch::core::vector3df &, const glitch::core::aabbox3df &, bool); // 0x7ed48
    bool CollideCameraWithWorld(const glitch::core::vector3df &, const glitch::core::vector3df &, float, glitch::core::vector3df &); // 0x7ef34
    bool CollideEllipsoidWithWorld(const glitch::core::vector3df &, const glitch::core::vector3df &, const glitch::core::vector3df &, glitch::core::vector3df &, glitch::core::vector3df &, bool &, bool, bool, bool); // 0x7f19a
    bool GetLowestRoot(float, float, float, float, float *); // 0x80846

    static int s_changeSlidingPlane; // 0x51682c

    int m_unk_0; // +0x0
    int m_unk_4; // +0x4
    int m_unk_8; // +0x8
    std::vector<glitch::core::triangle3df> m_unk_C; // +0xC
    std::vector<CCollisionZone *> m_unk_18; // +0x18
    char pad_24[4]; // +0x24
    CZone *m_zone; // +0x28
    float m_unk_2C; // +0x2C
    float m_unk_30; // +0x30
    float m_unk_34; // +0x34
    float m_unk_38; // +0x38
    float m_unk_3C; // +0x3C
    float m_unk_40; // +0x40
    glitch::core::vector3df m_unk_44; // +0x44
    float m_unk_50; // +0x50
    float m_unk_54; // +0x54
    float m_unk_58; // +0x58
    CGameObject *m_unk_5C; // +0x5C
    CGameObject *m_unk_60; // +0x60
    CGameObject *m_unk_64; // +0x64
    float m_unk_68; // +0x68
    float m_unk_6C; // +0x6C
    float m_unk_70; // +0x70
    glitch::core::triangle3df m_unk_74; // +0x74
    float m_unk_98; // +0x98
    bool m_unk_9C; // +0x9C
    int m_unk_A0; // +0xA0
    std::vector<int> m_unk_A4; // +0xA4
    std::vector<glitch::core::triangle3df> m_unk_B0; // +0xB0
    glitch::core::vector3df m_unk_BC; // +0xBC
    bool m_unk_C8; // +0xC8
};
SIZE_IS(CCollisionManager, 0xCC);
AT(CCollisionManager, m_unk_0, 0x0);
AT(CCollisionManager, m_unk_58, 0x58);
AT(CCollisionManager, m_unk_C8, 0xC8);

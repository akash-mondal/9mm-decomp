#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/core/vector3d.h"

// size 0x2C
struct CCoverPoint {
    ~CCoverPoint(); // 0xfe454
    CCoverPoint(CGameObject *); // 0xfe692
    bool Init(CZone *); // 0xfe45a
    void InitFrom(const CContainerCoverPoint *, const glitch::core::matrix4 &, const glitch::core::matrix4 &); // 0xfe500

    CGameObject *m_unk_0; // +0x0
    CGameObject *m_gameObject; // +0x4
    bool m_unk_8; // +0x8
    glitch::core::vector3df m_unk_C; // +0xC
    glitch::core::vector3df m_unk_18; // +0x18
    unsigned int m_unk_24; // +0x24
    float m_unk_28; // +0x28
};
SIZE_IS(CCoverPoint, 0x2C);
AT(CCoverPoint, m_unk_0, 0x0);
AT(CCoverPoint, m_unk_C, 0xC);
AT(CCoverPoint, m_unk_28, 0x28);

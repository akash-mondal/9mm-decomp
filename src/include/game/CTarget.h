#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/core/vector3d.h"

// size 0x20
struct CTarget {

    CGameObject *m_gameObject; // +0x0
    unsigned int m_unk_4; // +0x4
    float m_unk_8; // +0x8
    float m_unk_C; // +0xC
    glitch::core::vector3df m_unk_10; // +0x10
    CZone *m_zone; // +0x1C

    void SetFlag(unsigned int flag) { m_unk_4 |= flag; }
    void SetPosition(const glitch::core::vector3df &position, CZone *zone)
    {
        m_unk_10 = position;
        m_zone = zone;
    }

    bool operator<(const CTarget &other) const
    {
        bool visible = (m_unk_4 & 2) != 0;
        bool otherVisible = (other.m_unk_4 & 2) != 0;
        if (visible != otherVisible)
            return visible;
        return m_unk_C < other.m_unk_C;
    }
};
SIZE_IS(CTarget, 0x20);
AT(CTarget, m_gameObject, 0x0);
AT(CTarget, m_unk_C, 0xC);
AT(CTarget, m_zone, 0x1C);

#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/core/vector3d.h"
#include "game/IEvent.h"

// size 0x38; id 0x1C
struct EvBulletTravel : IEvent {
    HEADER_INLINE virtual int GetSize() const; // slot +0x00 0x75a42

    HEADER_INLINE EvBulletTravel(const glitch::core::vector3df &, const glitch::core::vector3df &, float, int, float, void *, void *, int); // 0x75c12

    glitch::core::vector3df m_from; // +0x8
    glitch::core::vector3df m_to; // +0x14
    float m_unk_20; // +0x20
    int m_unk_24; // +0x24
    float m_radius; // +0x28
    void *m_unk_2C; // +0x2C
    void *m_shooter; // +0x30
    int m_unk_34; // +0x34
};
SIZE_IS(EvBulletTravel, 0x38);
AT(EvBulletTravel, m_unk_34, 0x34);

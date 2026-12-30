#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/IEvent.h"

// size 0xC; id 0x1D
struct EvBulletHit : IEvent {
    EvBulletHit() {}
    EvBulletHit(CGameObject * shooter) : IEvent(0x1D), m_shooter(shooter) {}
    HEADER_INLINE virtual int GetSize() const; // slot +0x00 0xe4c7c

    CGameObject *m_shooter; // +0x8
};
SIZE_IS(EvBulletHit, 0xC);
AT(EvBulletHit, m_shooter, 0x8);

#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

// size 0x8
struct TGroupMember {

    CGameObject *m_gameObject; // +0x0
    int m_unk_4; // +0x4
};
SIZE_IS(TGroupMember, 0x8);
AT(TGroupMember, m_gameObject, 0x0);
AT(TGroupMember, m_unk_4, 0x4);

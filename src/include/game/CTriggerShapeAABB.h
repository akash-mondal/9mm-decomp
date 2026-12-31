#pragma once
#include "std.h"
#include "fwd.h"
#include "game/ITriggerShape.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/core/aabbox3d.h"

// size 0x1C
struct CTriggerShapeAABB : ITriggerShape {
    virtual bool IntersectWith(const Capsule &); // slot +0x00 0xe59da

    CTriggerShapeAABB(CGameObject *, const CComponentBuiltinBox *) __attribute__((nothrow)); // 0xe5d76

    glitch::core::aabbox3df m_unk_4; // +0x4
};
SIZE_IS(CTriggerShapeAABB, 0x1C);
AT(CTriggerShapeAABB, m_unk_4, 0x4);

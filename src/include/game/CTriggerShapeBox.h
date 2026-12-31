#pragma once
#include "std.h"
#include "fwd.h"
#include "game/ITriggerShape.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/core/CMatrix4.h"
#include "glitch/core/aabbox3d.h"

// size 0x60
struct CTriggerShapeBox : ITriggerShape {
    virtual bool IntersectWith(const Capsule &); // slot +0x00 0xe5c3e

    CTriggerShapeBox(CGameObject *, const CComponentBuiltinBox *); // 0xe5a2e

    glitch::core::aabbox3df m_unk_4; // +0x4
    glitch::core::matrix4 m_unk_1C; // +0x1C
};
SIZE_IS(CTriggerShapeBox, 0x60);
AT(CTriggerShapeBox, m_unk_4, 0x4);
AT(CTriggerShapeBox, m_unk_1C, 0x1C);

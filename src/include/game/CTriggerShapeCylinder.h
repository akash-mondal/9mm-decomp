#pragma once
#include "std.h"
#include "fwd.h"
#include "game/ITriggerShape.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/CComponentBuiltinCylinder.h"
#include "game/CGameObject.h"
#include "game/Capsule.h"

// size 0x20
struct CTriggerShapeCylinder : ITriggerShape {
    virtual bool IntersectWith(const Capsule &); // slot +0x00 0xe5980

    CTriggerShapeCylinder(const CGameObject *object, const CComponentBuiltinCylinder *cylinder)
    {
        m_unk_4.m_unk_0 = object->m_unk_58;
        m_unk_4.m_unk_C = m_unk_4.m_unk_0 + cylinder->m_unk_8 * object->m_scale.Z;
        m_unk_4.m_unk_18 = cylinder->m_unk_4 * object->m_scale.Z;
    }

    Capsule m_unk_4; // +0x4
};
SIZE_IS(CTriggerShapeCylinder, 0x20);
AT(CTriggerShapeCylinder, m_unk_4, 0x4);

#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/core/vector3d.h"

// size 0x20
struct CTriggerShapeCylinder {
    virtual bool IntersectWith(const Capsule &); // slot +0x00 0xe5980

    glitch::core::vector3df m_unk_4; // +0x4
    float m_unk_10; // +0x10
    float m_unk_14; // +0x14
    float m_unk_18; // +0x18
    float m_unk_1C; // +0x1C
};
SIZE_IS(CTriggerShapeCylinder, 0x20);
AT(CTriggerShapeCylinder, m_unk_4, 0x4);
AT(CTriggerShapeCylinder, m_unk_14, 0x14);
AT(CTriggerShapeCylinder, m_unk_1C, 0x1C);

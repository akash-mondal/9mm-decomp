#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/vector3d.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/core/quaternion.h"

// size about 0x3C (never allocated alone)
struct TCinematicObject {

    TCinematicObject() : m_unk_8(0.0f, 0.0f, 0.0f), m_unk_14(0.0f, 0.0f, 0.0f) {}

    CGameObject *m_gameObject; // +0x0
    bool m_unk_4; // +0x4
    char pad_5[3]; // +0x5
    glitch::core::vector3df m_unk_8; // +0x8
    glitch::core::vector3df m_unk_14; // +0x14
    glitch::core::quaternion m_unk_20; // +0x20
    std::vector<TScriptEvent> m_unk_30; // +0x30
};
SIZE_IS(TCinematicObject, 0x3C); // estimated
AT(TCinematicObject, m_gameObject, 0x0);
AT(TCinematicObject, m_unk_30, 0x30);

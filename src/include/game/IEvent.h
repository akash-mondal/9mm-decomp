#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/core/vector3d.h"

// size about 0x38 (never allocated alone)
struct IEvent {
    virtual int GetSize() const = 0; // slot +0x00

    unsigned int m_unk_4; // +0x4
    glitch::core::vector3df m_unk_8; // +0x8
    glitch::core::vector3df m_unk_14; // +0x14
    float m_unk_20; // +0x20
    int m_unk_24; // +0x24
    float m_unk_28; // +0x28
    CGameObject *m_unk_2C; // +0x2C
    CGameObject *m_unk_30; // +0x30
    int m_unk_34; // +0x34
};
SIZE_IS(IEvent, 0x38); // estimated
AT(IEvent, m_unk_4, 0x4);
AT(IEvent, m_unk_24, 0x24);
AT(IEvent, m_unk_34, 0x34);

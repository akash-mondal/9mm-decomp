#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/IUpdatable.h"

// size about 0x5C (never allocated alone)
struct GyroscopeBase : IUpdatable {
    virtual ~GyroscopeBase(); // slot +0x00 0x53dd2
    virtual void update(float); // slot +0x08 0x53de0
    virtual void moved(float, float, float, float, float, float); // slot +0x0C 0x53ca4

    GyroscopeBase(); // 0x53c5a
    void RegisterForEvents(GyroscopeControl *); // 0x53da0

    float m_unk_4; // +0x4
    float m_unk_8; // +0x8
    float m_unk_C; // +0xC
    float m_unk_10; // +0x10
    float m_unk_14; // +0x14
    float m_unk_18; // +0x18
    float m_unk_1C; // +0x1C
    float m_unk_20; // +0x20
    float m_unk_24; // +0x24
    float m_unk_28; // +0x28
    char pad_2C[8]; // +0x2C
    float m_unk_34; // +0x34
    char pad_38[8]; // +0x38
    float m_unk_40; // +0x40
    float m_unk_44; // +0x44
    float m_unk_48; // +0x48
    float m_unk_4C; // +0x4C
    float m_unk_50; // +0x50
    float m_unk_54; // +0x54
    GyroscopeControl *m_gyroscopeControl; // +0x58
};
SIZE_IS(GyroscopeBase, 0x5C); // estimated
AT(GyroscopeBase, m_unk_4, 0x4);
AT(GyroscopeBase, m_unk_28, 0x28);
AT(GyroscopeBase, m_gyroscopeControl, 0x58);
